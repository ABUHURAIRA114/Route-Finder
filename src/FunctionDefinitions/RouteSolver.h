#pragma once

#include "../Classes/RouteSolver.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <unordered_set>

namespace RouteSolverDetails
{
    const double Infinity = std::numeric_limits<double>::infinity();

    void Validate(const RouteCostMatrix& costs, std::size_t startIndex)
    {
        const std::size_t count = costs.size();
        if (count == 0)
            throw std::invalid_argument("Route requires at least one stop.");
        if (startIndex >= count)
            throw std::invalid_argument("Route start index is out of range.");
        for (std::size_t i = 0; i < count; ++i)
        {
            if (costs[i].size() != count)
                throw std::invalid_argument("Route cost matrix must be square.");
            for (std::size_t j = 0; j < count; ++j)
            {
                const double cost = costs[i][j];
                if (std::isnan(cost) || cost < 0.0)
                    throw std::invalid_argument(
                        "Route costs must be non-negative or infinity.");
            }
        }
    }

    RouteOption MakeOption(const RouteCostMatrix& costs,
                           const std::vector<std::size_t>& order,
                           bool returnToStart)
    {
        RouteOption option;
        option.stopOrder = order;
        for (std::size_t i = 1; i < order.size(); ++i)
        {
            const double leg = costs[order[i - 1]][order[i]];
            if (!std::isfinite(leg)) return RouteOption();
            option.legCosts.push_back(leg);
            option.totalCost += leg;
        }
        if (returnToStart)
        {
            const double leg = costs[order.back()][order.front()];
            if (!std::isfinite(leg)) return RouteOption();
            option.legCosts.push_back(leg);
            option.totalCost += leg;
        }
        return option;
    }

    bool Better(const RouteOption& left, const RouteOption& right)
    {
        if (left.stopOrder.empty()) return false;
        if (right.stopOrder.empty()) return true;
        if (left.totalCost != right.totalCost)
            return left.totalCost < right.totalCost;
        return left.stopOrder < right.stopOrder;
    }

    void KeepBest(std::vector<RouteOption>& options, const RouteOption& option,
                  std::size_t limit)
    {
        if (option.stopOrder.empty() || limit == 0) return;
        for (std::size_t i = 0; i < options.size(); ++i)
        {
            if (options[i].stopOrder == option.stopOrder)
            {
                if (!Better(option, options[i])) return;
                options.erase(options.begin() + i);
                break;
            }
        }
        std::vector<RouteOption>::iterator position =
            std::lower_bound(options.begin(), options.end(), option, Better);
        options.insert(position, option);
        if (options.size() > limit) options.pop_back();
    }

    RouteResult MakeResult(const std::vector<RouteOption>& options)
    {
        if (options.empty())
            throw std::runtime_error("No complete route exists for the given costs.");
        RouteResult result;
        result.stopOrder = options.front().stopOrder;
        result.legCosts = options.front().legCosts;
        result.totalCost = options.front().totalCost;
        result.alternatives.assign(options.begin() + 1, options.end());
        return result;
    }

    std::vector<std::size_t> NearestNeighbor(
        const RouteCostMatrix& costs, std::size_t startIndex,
        std::size_t firstStop)
    {
        const std::size_t count = costs.size();
        std::vector<bool> visited(count, false);
        std::vector<std::size_t> order;
        order.reserve(count);
        order.push_back(startIndex);
        visited[startIndex] = true;
        if (firstStop != startIndex)
        {
            if (!std::isfinite(costs[startIndex][firstStop]))
                return std::vector<std::size_t>();
            order.push_back(firstStop);
            visited[firstStop] = true;
        }

        while (order.size() < count)
        {
            const std::size_t current = order.back();
            std::size_t next = count;
            double bestCost = Infinity;
            for (std::size_t candidate = 0; candidate < count; ++candidate)
            {
                if (visited[candidate]) continue;
                if (costs[current][candidate] < bestCost)
                {
                    bestCost = costs[current][candidate];
                    next = candidate;
                }
            }
            if (next == count) return std::vector<std::size_t>();
            visited[next] = true;
            order.push_back(next);
        }
        return order;
    }

    RouteOption ImproveTwoOpt(const RouteCostMatrix& costs,
                              const std::vector<std::size_t>& initial,
                              const RouteSolveOptions& options,
                              const std::chrono::steady_clock::time_point& deadline)
    {
        RouteOption best = MakeOption(costs, initial, options.returnToStart);
        if (best.stopOrder.empty()) return best;

        // Full-cost reevaluation preserves correctness for asymmetric matrices.
        // Each pass considers O(N^2) reversals and each evaluation costs O(N).
        for (std::size_t iteration = 0; iteration < options.maxIterations; ++iteration)
        {
            bool improved = false;
            RouteOption passBest = best;
            for (std::size_t first = 1; first + 1 < best.stopOrder.size(); ++first)
            {
                for (std::size_t last = first + 1; last < best.stopOrder.size(); ++last)
                {
                    if (std::chrono::steady_clock::now() >= deadline)
                        return best;
                    std::vector<std::size_t> candidateOrder = best.stopOrder;
                    std::reverse(candidateOrder.begin() + first,
                                 candidateOrder.begin() + last + 1);
                    RouteOption candidate =
                        MakeOption(costs, candidateOrder, options.returnToStart);
                    if (Better(candidate, passBest))
                    {
                        passBest = candidate;
                        improved = true;
                    }
                }
            }
            if (!improved) break;
            best = passBest;
        }
        return best;
    }
}

void ValidateUniqueStopNames(const std::vector<std::string>& names)
{
    std::unordered_set<std::string> seen;
    for (std::size_t i = 0; i < names.size(); ++i)
        if (!seen.insert(names[i]).second)
            throw std::invalid_argument("Duplicate stop name: " + names[i]);
}

RouteCostMatrix BuildRouteCostMatrix(
    std::size_t stopCount, const RouteCostFunction& costFunction)
{
    if (!costFunction)
        throw std::invalid_argument("Route cost function must be provided.");
    RouteCostMatrix matrix(stopCount, std::vector<double>(stopCount, 0.0));
    for (std::size_t i = 0; i < stopCount; ++i)
        for (std::size_t j = 0; j < stopCount; ++j)
            if (i != j) matrix[i][j] = costFunction(i, j);
    return matrix;
}

double HaversineDistanceMeters(const RouteCoordinate& from,
                               const RouteCoordinate& to)
{
    if (!std::isfinite(from.latitude) || !std::isfinite(from.longitude) ||
        !std::isfinite(to.latitude) || !std::isfinite(to.longitude) ||
        from.latitude < -90.0 || from.latitude > 90.0 ||
        to.latitude < -90.0 || to.latitude > 90.0 ||
        from.longitude < -180.0 || from.longitude > 180.0 ||
        to.longitude < -180.0 || to.longitude > 180.0)
        throw std::invalid_argument("Latitude or longitude is out of range.");

    const double radians = 3.14159265358979323846 / 180.0;
    const double latitude1 = from.latitude * radians;
    const double latitude2 = to.latitude * radians;
    const double latitudeDelta = (to.latitude - from.latitude) * radians;
    const double longitudeDelta = (to.longitude - from.longitude) * radians;
    const double sinLatitude = std::sin(latitudeDelta / 2.0);
    const double sinLongitude = std::sin(longitudeDelta / 2.0);
    const double haversine = std::min(1.0, sinLatitude * sinLatitude +
        std::cos(latitude1) * std::cos(latitude2) *
        sinLongitude * sinLongitude);
    return 6371000.0 * 2.0 *
        std::atan2(std::sqrt(haversine), std::sqrt(1.0 - haversine));
}

RouteCostMatrix BuildHaversineCostMatrix(
    const std::vector<RouteCoordinate>& coordinates)
{
    return BuildRouteCostMatrix(coordinates.size(),
        [&coordinates](std::size_t from, std::size_t to)
        {
            return HaversineDistanceMeters(coordinates[from], coordinates[to]);
        });
}

RouteResult HeldKarpRouteSolver::Solve(
    const RouteCostMatrix& costs, std::size_t startIndex,
    const RouteSolveOptions& options) const
{
    using namespace RouteSolverDetails;
    Validate(costs, startIndex);
    const std::size_t count = costs.size();
    if (count > 12)
        throw std::invalid_argument("Held-Karp is limited to 12 stops.");

    // Retaining complete paths for top K makes this O(K*N^3*2^N) time and
    // O(K*N^2*2^N) space; exact search is practical through 12 stops.
    const std::size_t stateCount = static_cast<std::size_t>(1) << count;
    const std::size_t keepCount = options.alternativeCount + 1;
    std::vector<std::vector<RouteOption> > dp(stateCount * count);
    const std::size_t startMask = static_cast<std::size_t>(1) << startIndex;
    RouteOption initial;
    initial.stopOrder.push_back(startIndex);
    dp[startMask * count + startIndex].push_back(initial);

    for (std::size_t mask = 0; mask < stateCount; ++mask)
    {
        if ((mask & startMask) == 0) continue;
        for (std::size_t last = 0; last < count; ++last)
        {
            const std::vector<RouteOption>& current = dp[mask * count + last];
            if (current.empty()) continue;
            for (std::size_t next = 0; next < count; ++next)
            {
                const std::size_t nextBit = static_cast<std::size_t>(1) << next;
                if ((mask & nextBit) != 0 ||
                    !std::isfinite(costs[last][next])) continue;
                std::vector<RouteOption>& destination =
                    dp[(mask | nextBit) * count + next];
                for (std::size_t p = 0; p < current.size(); ++p)
                {
                    RouteOption candidate = current[p];
                    candidate.stopOrder.push_back(next);
                    candidate.totalCost += costs[last][next];
                    KeepBest(destination, candidate, keepCount);
                }
            }
        }
    }

    std::vector<RouteOption> best;
    const std::size_t fullMask = stateCount - 1;
    for (std::size_t last = 0; last < count; ++last)
    {
        const std::vector<RouteOption>& finals = dp[fullMask * count + last];
        for (std::size_t p = 0; p < finals.size(); ++p)
        {
            RouteOption option = finals[p];
            if (options.returnToStart)
            {
                const double finalLeg = costs[last][startIndex];
                if (!std::isfinite(finalLeg)) continue;
                option.legCosts.push_back(finalLeg);
                option.totalCost += finalLeg;
            }
            KeepBest(best, option, keepCount);
        }
    }
    for (std::size_t i = 0; i < best.size(); ++i)
    {
        best[i].legCosts.clear();
        for (std::size_t leg = 1; leg < best[i].stopOrder.size(); ++leg)
            best[i].legCosts.push_back(
                costs[best[i].stopOrder[leg - 1]][best[i].stopOrder[leg]]);
        if (options.returnToStart)
            best[i].legCosts.push_back(
                costs[best[i].stopOrder.back()][startIndex]);
    }
    return MakeResult(best);
}

RouteResult HeuristicRouteSolver::Solve(
    const RouteCostMatrix& costs, std::size_t startIndex,
    const RouteSolveOptions& options) const
{
    using namespace RouteSolverDetails;
    Validate(costs, startIndex);
    const std::size_t count = costs.size();

    // With up to N starting choices, 2-opt costs O(I*N^4) time overall
    // (I is maxIterations) and O(N+K*N) working/result space. Full-cost
    // reevaluation keeps reversals correct for asymmetric costs.
    std::vector<std::size_t> firstStops;
    for (std::size_t stop = 0; stop < count; ++stop)
        if (stop != startIndex && std::isfinite(costs[startIndex][stop]))
            firstStops.push_back(stop);
    std::sort(firstStops.begin(), firstStops.end(),
        [&costs, startIndex](std::size_t left, std::size_t right)
        {
            if (costs[startIndex][left] != costs[startIndex][right])
                return costs[startIndex][left] < costs[startIndex][right];
            return left < right;
        });
    if (count == 1) firstStops.push_back(startIndex);

    std::vector<RouteOption> best;
    const std::size_t keepCount = options.alternativeCount + 1;
    const std::chrono::steady_clock::time_point deadline =
        std::chrono::steady_clock::now() +
        std::chrono::milliseconds(options.timeLimitMilliseconds);
    for (std::size_t i = 0; i < firstStops.size(); ++i)
    {
        if (i > 0 && std::chrono::steady_clock::now() >= deadline) break;
        std::vector<std::size_t> order =
            NearestNeighbor(costs, startIndex, firstStops[i]);
        if (order.empty()) continue;
        RouteOption candidate = ImproveTwoOpt(costs, order, options, deadline);
        KeepBest(best, candidate, keepCount);
    }
    return MakeResult(best);
}

RouteResult AdaptiveRouteSolver::Solve(
    const RouteCostMatrix& costs, std::size_t startIndex,
    const RouteSolveOptions& options) const
{
    // Held-Karp grows exponentially, so use it only through 12 stops; larger
    // lists use bounded nearest-neighbor and 2-opt search.
    if (costs.size() <= 12)
        return HeldKarpRouteSolver().Solve(costs, startIndex, options);
    return HeuristicRouteSolver().Solve(costs, startIndex, options);
}
