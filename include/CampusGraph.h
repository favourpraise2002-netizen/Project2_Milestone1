// Purpose: Define the campus graph and navigation functions.
// Module owner: Ken
// Responsibilities: Building and connection management,
// BFS reachability, shortest path and connectivity reporting.

#pragma once

#include "Utils.h"
#include <cstddef>
#include <string>
#include <vector>

class CampusGraph {
public:
    // Load buildings in the order they appear in the file.
    LoadCounts loadBuildings(const std::string& path);

    // Load undirected connections in file order and reject duplicates.
    LoadCounts loadConnections(const std::string& path);

    // Return the stored spelling of a building name, or nullptr if unknown.
    const std::string* canonicalName(const std::string& name) const;

    // Print buildings and their neighbors in insertion order.
    void display() const;

    // Print building and connection totals and each building's degree.
    void statistics() const;

    // Print reachable buildings and their distances from the start.
    void bfs(const std::string& startName) const;

    // Print the route with the fewest connections between two buildings.
    void shortestPath(const std::string& startName,
                      const std::string& destinationName) const;

    // Print degree leaders, isolated buildings, and the component count.
    void connectivityReport() const;

    std::size_t buildingCount() const { return buildings_.size(); }

private:
    struct Building {
        std::string name;
        std::vector<std::size_t> neighbors;
    };

    std::vector<Building> buildings_;
    std::size_t edgeCount_ = 0;

    // Return the building's index, or buildingCount() if unknown.
    std::size_t indexOf(const std::string& name) const;

    // Return BFS visit order and record each building's first parent.
    // A parent equal to buildingCount() marks an unvisited building.
    std::vector<std::size_t> breadthFirst(
        std::size_t start, std::vector<std::size_t>& parents) const;
};