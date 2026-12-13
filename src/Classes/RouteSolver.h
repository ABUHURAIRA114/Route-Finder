#pragma once

#include <cstddef>
#include <functional>
#include <string>
#include <vector>

typedef std::vector<std::vector<double> > RouteCostMatrix;

struct RouteCoordinate
{
    double latitude;
    double longitude;

    RouteCoordinate(double latitude, double longitude)
        : latitude(latitude), longitude(longitude) {}
};

struct RouteOption
{
    std::vector<std::size_t> stopOrder;
    std::vector<double> legCosts;
    double totalCost;

    RouteOption() : totalCost(0.0) {}
};

struct RouteResult : RouteOption
{
    std::vector<RouteOption> alternatives;
};

struct RouteSolveOptions
{
    bool returnToStart;
    std::size_t alternativeCount;
    std::size_t maxIterations;
    unsigned int timeLimitMilliseconds;

    RouteSolveOptions()
        : returnToStart(true), alternativeCount(3), maxIterations(1000),
          timeLimitMilliseconds(100) {}
};

typedef std::function<double(std::size_t, std::size_t)> RouteCostFunction;

void ValidateUniqueStopNames(const std::vector<std::string>& names);
RouteCostMatrix BuildRouteCostMatrix(
    std::size_t stopCount, const RouteCostFunction& costFunction);
RouteCostMatrix BuildHaversineCostMatrix(
    const std::vector<RouteCoordinate>& coordinates);
double HaversineDistanceMeters(const RouteCoordinate& from,
                               const RouteCoordinate& to);

struct RouteSolver
{
    virtual ~RouteSolver() {}
    virtual RouteResult Solve(const RouteCostMatrix& costs,
                              std::size_t startIndex,
                              const RouteSolveOptions& options =
                                  RouteSolveOptions()) const = 0;
};

struct HeldKarpRouteSolver : RouteSolver
{
    RouteResult Solve(const RouteCostMatrix& costs, std::size_t startIndex,
                      const RouteSolveOptions& options =
                          RouteSolveOptions()) const;
};

struct HeuristicRouteSolver : RouteSolver
{
    RouteResult Solve(const RouteCostMatrix& costs, std::size_t startIndex,
                      const RouteSolveOptions& options =
                          RouteSolveOptions()) const;
};

struct AdaptiveRouteSolver : RouteSolver
{
    RouteResult Solve(const RouteCostMatrix& costs, std::size_t startIndex,
                      const RouteSolveOptions& options =
                          RouteSolveOptions()) const;
};
