// Purpose: Define facility records, searching, validation and reporting.
// Module owner: Favour Oviosa
// Responsibilities: Facility management, ID search testing,
// name and category searches, and category reporting.

#pragma once
#include "Utils.h"
#include "HashTable.h"
#include <string>
#include <vector>

class CampusGraph;

struct Facility {
    std::string id;
    std::string name;
    std::string building;
    std::string category;
};

class FacilityDatabase {
public:
    // Start with 17 dynamically growing chains; no hard limit on records.
    FacilityDatabase() = default;

    // Load valid facilities and use building spelling from accepted graph vertices.
    LoadCounts load(const std::string& path, const CampusGraph& graph);

    // Display all accepted facility records in source order.
    void display() const;

    // Display each category with its facility count and percentage.
    void displayCategoryReport() const;

    // Search by ID using the custom hash table.
    void searchID(const std::string& userInput) const;

    // Search by complete facility name, ignoring capitalization.
    void searchName(const std::string& userInput) const;

    // Search by complete category, ignoring capitalization.
    void searchCategory(const std::string& userInput) const;

    // Print capacity, accepted keys and collision count.
    void printHashDiagnostics() const;

private:
    std::vector<Facility> facilities_;
    HashTable ids_;

    // Facility IDs must be exactly F followed by three digits.
    static bool validID(const std::string& id);
};
