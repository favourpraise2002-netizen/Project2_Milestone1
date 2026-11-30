// Purpose: Load campus data and coordinate the interactive menu.
// Module owner: Ademola
// Responsibilities: Menu integration, input validation,
// file loading coordination and program execution.

#include "CampusGraph.h"
#include "DepartmentTree.h"
#include "FacilityDatabase.h"
#include "Utils.h"
#include <iostream>
#include <string>

// Display the final menu with options 1-17 and exit options 0 and 18.
static void printMenu() {
    std::cout << "\n--- Smart Campus: Final ---\n"
              << "1. View all facilities\n"
              << "2. Search facility by ID\n"
              << "3. Search facility by name\n"
              << "4. Search facility by category\n"
              << "5. View campus graph\n"
              << "6. Display graph counts and degrees\n"
              << "7. Find reachable buildings (BFS)\n"
              << "8. Find shortest path (BFS)\n"
              << "9. Add department\n"
              << "10. Search department\n"
              << "11. Display department hierarchy\n"
              << "12. Preorder traversal\n"
              << "13. Postorder traversal\n"
              << "14. Level-order traversal\n"
              << "15. Department statistics\n"
              << "16. Facility category report\n"
              << "17. Graph connectivity report\n"
              << "18. Exit\n0. Exit\nChoice: ";}
// grabs a whole line so names with spaces work, blank names get an error
static bool getNonblankName(const std::string& prompt, std::string& name) {
    std::cout << prompt;
    if (!std::getline(std::cin, name)) return false;
    name = trim(name);
    if (name.empty()) std::cout << "Error: name cannot be blank.\n";
    return !name.empty();
}
// Convert input to a menu number from 0 to 18, or return -1 if invalid.
static int parseChoice(const std::string& line) {
    std::string s = trim(line);
    if (s.empty()) return -1;
    for (char ch : s) if (ch < '0' || ch > '9') return -1;
    if (s.size() > 2) return -1;
    int choice = std::stoi(s);
    return (choice >= 0 && choice <= 18) ? choice : -1;
}
// main just loads stuff and runs the menu, the classes do the real work
int main(int argc, char* argv[]) {
    if (argc > 2) { std::cerr << "Usage: " << argv[0] << " [data-directory]\n"; return 1; }
    const std::string directory = argc == 2 ? argv[1] : "data";
    CampusGraph campus;
    FacilityDatabase facilities;
    DepartmentTree departments;
    printSummary("buildings.txt", campus.loadBuildings(dataPath(directory, "buildings.txt")));
    printSummary("connections.txt", campus.loadConnections(dataPath(directory, "connections.txt")));
    printSummary("facilities.txt", facilities.load(dataPath(directory, "facilities.txt"), campus));
    facilities.printHashDiagnostics();
    printSummary("departments.txt", departments.load(dataPath(directory, "departments.txt")));
    while (true) {
        printMenu();
        std::string input;
        if (!std::getline(std::cin, input)) { std::cout << "\nExiting.\n"; break; }
        const int choice = parseChoice(input);
        if (choice == 0 || choice == 18) { std::cout << "Exiting.\n"; break; }
        std::string name, other, reason;
        switch (choice) {
            case 1: facilities.display(); break;
            case 2:
                if (getNonblankName("Facility ID: ", name)) facilities.searchID(name);
                break;
            case 3:
                if (getNonblankName("Facility name: ", name)) facilities.searchName(name);
                break;
            case 4:
                if (getNonblankName("Category: ", name)) facilities.searchCategory(name);
                break;
            case 5: campus.display(); break;
            case 6: campus.statistics(); break;
            case 7:
                if (getNonblankName("Starting building: ", name)) campus.bfs(name);
                break;
            case 8:
                if (getNonblankName("Starting building: ", name) &&
                    getNonblankName("Destination building: ", other))
                    campus.shortestPath(name, other);
                break;
            case 9:
                if (!getNonblankName("New department name: ", name)) break;
                if (!departments.isEmpty() && !getNonblankName("Parent department: ", other)) break;
                if (departments.addDepartment(name, other, reason)) std::cout << "Added department: " << name << '\n';
                else std::cout << "Error: " << reason << '\n';
                break;
            case 10:
                if (departments.isEmpty()) { std::cout << "No departments are loaded.\n"; break; }
                if (getNonblankName("Department name: ", name)) departments.searchAndDisplay(name);
                break;
            case 11: departments.displayHierarchy(); break;
            case 12: departments.displayPreorder(); break;
            case 13: departments.displayPostorder(); break;
            case 14: departments.displayLevelOrder(); break;
            case 15: departments.displayStatistics(); break;
            case 16: facilities.displayCategoryReport(); break;
            case 17: campus.connectivityReport(); break;
            default: std::cout << "Error: invalid menu choice.\n"; break;
        }
    }
    return 0;
}
