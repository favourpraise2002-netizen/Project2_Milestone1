// Purpose: Manage campus buildings, connections and navigation.
// Module owner: Ken
// Responsibilities: Campus graph, BFS reachability,
// shortest path and graph connectivity reporting.

#include "CampusGraph.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <queue>

// Find a building by name, ignoring case and outer whitespace.
std::size_t CampusGraph::indexOf(const std::string& name) const {
    const std::string normalized = upper(trim(name));
    for (std::size_t i = 0; i < buildings_.size(); ++i) {
        if (upper(buildings_[i].name) == normalized) {
            return i;
        }
    }
    return buildingCount();
}

// Return the spelling used in the building file.
const std::string* CampusGraph::canonicalName(const std::string& name) const {
    const auto index = indexOf(name);
    return index == buildingCount() ? nullptr : &buildings_[index].name;
}

// Load unique, nonempty building names in file order.
LoadCounts CampusGraph::loadBuildings(const std::string& path) {
    LoadCounts counts;
    std::ifstream in(path);
    if (!in) {
        std::cout << "ERROR cannot open " << path << '\n';
        return counts;
    }

    std::string line;
    std::size_t lineNum = 0;
    while (std::getline(in, line)) {
        ++lineNum;
        if (ignoreLine(line)) {
            continue;
        }

        const auto fields = splitFields(line, '|');
        std::string reason;
        if (fields.size() != 1) {
            reason = "expected one building-name field";
        } else if (fields[0].empty()) {
            reason = "empty building name";
        } else if (indexOf(fields[0]) != buildingCount()) {
            reason = "duplicate building name";
        }

        if (!reason.empty()) {
            warnRecord(path, lineNum, reason);
            ++counts.rejected;
            continue;
        }

        buildings_.push_back({fields[0], {}});
        ++counts.accepted;
    }
    return counts;
}

// Add each valid walkway to both buildings' neighbor lists.
LoadCounts CampusGraph::loadConnections(const std::string& path) {
    LoadCounts counts;
    std::ifstream in(path);
    if (!in) {
        std::cout << "ERROR cannot open " << path << '\n';
        return counts;
    }

    std::string line;
    std::size_t lineNum = 0;
    while (std::getline(in, line)) {
        ++lineNum;
        if (ignoreLine(line)) {
            continue;
        }

        const auto fields = splitFields(line, '|');
        std::string reason;
        std::size_t first = buildingCount();
        std::size_t second = buildingCount();

        if (fields.size() != 2) {
            reason = "expected two building fields";
        } else if (fields[0].empty() || fields[1].empty()) {
            reason = "empty building name";
        } else {
            first = indexOf(fields[0]);
            second = indexOf(fields[1]);

            if (first == buildingCount()) {
                reason = "unknown building: " + fields[0];
            } else if (second == buildingCount()) {
                reason = "unknown building: " + fields[1];
            } else if (first == second) {
                reason = "self-connection";
            } else {
                const auto& neighbors = buildings_[first].neighbors;
                if (std::find(neighbors.begin(), neighbors.end(), second) != neighbors.end()) {
                    reason = "duplicate or reversed connection";
                }
            }
        }

        if (!reason.empty()) {
            warnRecord(path, lineNum, reason);
            ++counts.rejected;
            continue;
        }

        buildings_[first].neighbors.push_back(second);
        buildings_[second].neighbors.push_back(first);
        ++edgeCount_;
        ++counts.accepted;
    }
    return counts;
}

// Print buildings and neighbors in insertion order.
void CampusGraph::display() const {
    if (buildings_.empty()) {
        std::cout << "No buildings available.\n";
        return;
    }

    for (const auto& building : buildings_) {
        std::cout << building.name << ": ";
        if (building.neighbors.empty()) {
            std::cout << "(no connections)";
        } else {
            for (std::size_t i = 0; i < building.neighbors.size(); ++i) {
                if (i > 0) {
                    std::cout << ", ";
                }
                std::cout << buildings_[building.neighbors[i]].name;
            }
        }
        std::cout << '\n';
    }
}

// Print graph totals and the degree of every building.
void CampusGraph::statistics() const {
    std::cout << "Total buildings: " << buildingCount()
              << "\nTotal connections: " << edgeCount_ << '\n';
    if (buildings_.empty()) {
        std::cout << "No buildings available.\n";
    }

    for (const auto& building : buildings_) {
        std::cout << building.name << " - degree " << building.neighbors.size() << '\n';
    }
}

// Save each building's first parent when it joins the queue.
std::vector<std::size_t> CampusGraph::breadthFirst(
    std::size_t start, std::vector<std::size_t>& parents) const {
    std::vector<std::size_t> order;
    std::queue<std::size_t> pending;

    parents[start] = start;
    pending.push(start);

    while (!pending.empty()) {
        const auto current = pending.front();
        pending.pop();
        order.push_back(current);

        for (const auto neighbor : buildings_[current].neighbors) {
            if (parents[neighbor] == buildingCount()) {
                parents[neighbor] = current;
                pending.push(neighbor);
            }
        }
    }

    return order;
}

// Print reachable buildings and their distance from the start.
void CampusGraph::bfs(const std::string& startName) const {
    const auto start = indexOf(startName);
    if (start == buildingCount()) {
        std::cout << "Error: unknown building: " << trim(startName) << '\n';
        return;
    }

    std::vector<std::size_t> parents(buildingCount(), buildingCount());
    const auto order = breadthFirst(start, parents);
    std::vector<std::size_t> distances(buildingCount(), 0);

    for (const auto current : order) {
        if (current != start) {
            distances[current] = distances[parents[current]] + 1;
        }
        std::cout << buildings_[current].name
                  << " (distance " << distances[current] << ")\n";
    }

    std::cout << "Reachable: " << order.size()
              << " of " << buildingCount() << " buildings\n";
}

// Follow BFS parents backwards and print the route from start to destination.
void CampusGraph::shortestPath(const std::string& startName,
                               const std::string& destinationName) const {
    const auto start = indexOf(startName);
    const auto destination = indexOf(destinationName);

    if (start == buildingCount()) {
        std::cout << "Error: unknown building: " << trim(startName) << '\n';
    }
    if (destination == buildingCount()) {
        std::cout << "Error: unknown building: " << trim(destinationName) << '\n';
    }
    if (start == buildingCount() || destination == buildingCount()) {
        return;
    }

    std::vector<std::size_t> parents(buildingCount(), buildingCount());
    breadthFirst(start, parents);

    if (parents[destination] == buildingCount()) {
        std::cout << "No path from " << buildings_[start].name
                  << " to " << buildings_[destination].name << ".\n";
        return;
    }

    std::vector<std::size_t> path;
    for (auto current = destination; current != start; current = parents[current]) {
        path.push_back(current);
    }
    path.push_back(start);

    for (auto current = path.rbegin(); current != path.rend(); ++current) {
        std::cout << buildings_[*current].name << '\n';
    }
    std::cout << "Number of connections: " << path.size() - 1 << '\n';
}

// Report degree leaders, isolated buildings, and connected components.
void CampusGraph::connectivityReport() const {
    std::cout << "Total buildings: " << buildingCount()
              << "\nTotal connections: " << edgeCount_ << '\n';

    if (buildings_.empty()) {
        std::cout << "No buildings available.\n"
                  << "Highest degree: None\n"
                  << "Isolated buildings: None\n"
                  << "Connected components: 0\n";
        return;
    }

    std::size_t highestDegree = 0;
    for (const auto& building : buildings_) {
        highestDegree = std::max(highestDegree, building.neighbors.size());
    }

    std::cout << "Highest degree (" << highestDegree << "): ";
    std::string separator;
    for (const auto& building : buildings_) {
        if (building.neighbors.size() == highestDegree) {
            std::cout << separator << building.name;
            separator = ", ";
        }
    }
    std::cout << '\n';

    std::cout << "Isolated buildings: ";
    separator.clear();
    for (const auto& building : buildings_) {
        if (building.neighbors.empty()) {
            std::cout << separator << building.name;
            separator = ", ";
        }
    }
    if (separator.empty()) {
        std::cout << "None";
    }
    std::cout << '\n';

    std::vector<std::size_t> parents(buildingCount(), buildingCount());
    std::size_t components = 0;
    for (std::size_t index = 0; index < buildingCount(); ++index) {
        if (parents[index] == buildingCount()) {
            breadthFirst(index, parents);
            ++components;
        }
    }
    std::cout << "Connected components: " << components << '\n';
}
