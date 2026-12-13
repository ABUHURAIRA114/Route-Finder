#include "../src/FunctionDefinitions/RouteSolver.h"
#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

static void TestKnownFourStopOptimum()
{
    const RouteCoordinate points[] = {
        RouteCoordinate(0, 0), RouteCoordinate(0, 1),
        RouteCoordinate(1, 1), RouteCoordinate(1, 0)
    };
    RouteCostMatrix costs = BuildRouteCostMatrix(4,
        [&points](std::size_t from, std::size_t to)
        {
            const double dx = points[from].latitude - points[to].latitude;
            const double dy = points[from].longitude - points[to].longitude;
            return std::sqrt(dx * dx + dy * dy);
        });

    RouteResult result = HeldKarpRouteSolver().Solve(costs, 0);
    assert(std::fabs(result.totalCost - 4.0) < 1e-9);
    assert(result.stopOrder.front() == 0);
    assert(result.stopOrder.size() == 4);
    assert(result.legCosts.size() == 4);
}

static void TestSymmetricCosts()
{
    RouteCostMatrix costs = {
        {0, 2, 8, 9},
        {2, 0, 3, 7},
        {8, 3, 0, 4},
        {9, 7, 4, 0}
    };
    for (std::size_t i = 0; i < costs.size(); ++i)
        for (std::size_t j = 0; j < costs.size(); ++j)
            assert(costs[i][j] == costs[j][i]);

    RouteResult result = HeldKarpRouteSolver().Solve(costs, 0);
    assert(std::fabs(result.totalCost - 18.0) < 1e-9);
}

static void TestAsymmetricCosts()
{
    RouteCostMatrix costs = {
        {0, 1, 50, 50},
        {50, 0, 1, 50},
        {50, 50, 0, 1},
        {1, 50, 50, 0}
    };
    RouteResult result = HeldKarpRouteSolver().Solve(costs, 0);
    assert(result.totalCost == 4.0);
    assert((result.stopOrder == std::vector<std::size_t>{0, 1, 2, 3}));
    assert(result.alternatives.size() <= 3);

    RouteSolveOptions openOptions;
    openOptions.returnToStart = false;
    RouteResult openRoute = HeldKarpRouteSolver().Solve(
        costs, 0, openOptions);
    assert(openRoute.legCosts.size() == 3);
}

static void TestHeuristicAgainstExact()
{
    const std::size_t count = 12;
    const double pi = 3.14159265358979323846;
    std::vector<RouteCoordinate> points;
    for (std::size_t i = 0; i < count; ++i)
    {
        const double angle = 2.0 * pi * i / count;
        points.push_back(RouteCoordinate(std::sin(angle), std::cos(angle)));
    }
    RouteCostMatrix costs = BuildRouteCostMatrix(count,
        [&points](std::size_t from, std::size_t to)
        {
            const double dx = points[from].latitude - points[to].latitude;
            const double dy = points[from].longitude - points[to].longitude;
            return std::sqrt(dx * dx + dy * dy);
        });

    RouteSolveOptions options;
    options.alternativeCount = 0;
    const double optimal = HeldKarpRouteSolver().Solve(costs, 0, options).totalCost;
    const double heuristic =
        HeuristicRouteSolver().Solve(costs, 0, options).totalCost;
    assert(heuristic <= optimal * 1.05);
}

static void TestCostBuildersAndValidation()
{
    RouteCostMatrix asymmetric = BuildRouteCostMatrix(2,
        [](std::size_t from, std::size_t)
        {
            return from == 0 ? 7.0 : 3.0;
        });
    assert(asymmetric[0][0] == 0.0);
    assert(asymmetric[0][1] == 7.0);
    assert(asymmetric[1][0] == 3.0);

    const double oneDegree = HaversineDistanceMeters(
        RouteCoordinate(0, 0), RouteCoordinate(0, 1));
    assert(oneDegree > 111000.0 && oneDegree < 112000.0);

    bool rejectedEmpty = false;
    try { HeldKarpRouteSolver().Solve(RouteCostMatrix(), 0); }
    catch (const std::invalid_argument&) { rejectedEmpty = true; }
    assert(rejectedEmpty);

    bool rejectedStart = false;
    try { HeldKarpRouteSolver().Solve(asymmetric, 2); }
    catch (const std::invalid_argument&) { rejectedStart = true; }
    assert(rejectedStart);

    RouteResult single = HeldKarpRouteSolver().Solve(
        RouteCostMatrix(1, std::vector<double>(1, 0.0)), 0);
    assert(single.stopOrder.size() == 1);
    assert(single.totalCost == 0.0);
    assert(single.legCosts.size() == 1);

    ValidateUniqueStopNames(std::vector<std::string>{"Depot", "Stop A"});
    bool rejectedDuplicate = false;
    try
    {
        ValidateUniqueStopNames(
            std::vector<std::string>{"Depot", "Stop A", "Stop A"});
    }
    catch (const std::invalid_argument&) { rejectedDuplicate = true; }
    assert(rejectedDuplicate);

    const double infinity = std::numeric_limits<double>::infinity();
    RouteCostMatrix unreachable = {
        {0, 1, infinity},
        {infinity, 0, 1},
        {infinity, infinity, 0}
    };
    RouteSolveOptions openOptions;
    openOptions.returnToStart = false;
    assert(HeldKarpRouteSolver().Solve(unreachable, 0, openOptions).totalCost == 2.0);

    bool rejectedUnreachableLoop = false;
    try { HeldKarpRouteSolver().Solve(unreachable, 0); }
    catch (const std::runtime_error&) { rejectedUnreachableLoop = true; }
    assert(rejectedUnreachableLoop);
}

int main()
{
    TestKnownFourStopOptimum();
    TestSymmetricCosts();
    TestAsymmetricCosts();
    TestHeuristicAgainstExact();
    TestCostBuildersAndValidation();
    std::cout << "Route solver tests passed.\n";
}
