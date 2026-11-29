#include "CampusGraph.h"
#include "FacilityDatabase.h"
#include "DepartmentTree.h"
#include "StringUtils.h"
#include <iostream>
#include <string>
 
// prints out the final menu
static void printMenu() {
    std::cout << "\n===== Smart Campus Navigation and Facility Analytics =====\n"
              << " 1. View all facilities\n"
              << " 2. Search facility by ID\n"
              << " 3. Search facility by name\n"
              << " 4. Search facility by category\n"
              << " 5. View campus graph\n"
              << " 6. Display graph counts and degrees\n"
              << " 7. Find reachable buildings (BFS)\n"
              << " 8. Find shortest path (BFS)\n"
              << " 9. Add department\n"
              << "10. Search department\n"
              << "11. Display department hierarchy\n"
              << "12. Preorder traversal\n"
              << "13. Postorder traversal\n"
              << "14. Level-order traversal\n"
              << "15. Department statistics\n"
              << "16. Facility category report\n"
              << "17. Graph connectivity report\n"
              << " 0. Exit\n";
}
 
// reads one full line, trimmed. returns false at the end of input
static bool readLine(const std::string& prompt, std::string& out) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) return false;
    out = util::trim(line);
    return true;
}
 
// prompts for a name; prints an error and returns false if blank or input ended
static bool promptName(const std::string& prompt, std::string& out) {
    if (!readLine(prompt, out)) return false;
    if (out.empty()) { std::cout << "Error: name cannot be blank.\n"; return false; }
    return true;
}
 
// parse thru a menu choice: 1-2 digits, value 0-17 and returns -1 if invalid
static int parseChoice(const std::string& s) {
    if (s.empty() || s.size() > 2) return -1;
    int v = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] < '0' || s[i] > '9') return -1;
        v = v * 10 + (s[i] - '0');
    }
    return v <= 17 ? v : -1;
}
 
// join directory and filename
static std::string joinPath(const std::string& dir, const std::string& file) {
    if (dir.empty() || dir[dir.size() - 1] == '/') return dir + file;
    return dir + "/" + file;
}
 
int main(int argc, char* argv[]) {
    std::string dir = (argc > 1) ? argv[1] : "data";
    CampusGraph graph;
    FacilityDatabase facilities;
    DepartmentTree departments;
 
    // required load order 
    graph.loadBuildings(joinPath(dir, "buildings.txt"), "buildings.txt");
    graph.loadConnections(joinPath(dir, "connections.txt"), "connections.txt");
    facilities.loadFromFile(joinPath(dir, "facilities.txt"), "facilities.txt", graph);
    departments.loadFromFile(joinPath(dir, "departments.txt"), "departments.txt");
 
    std::string input;
    while (true) {
        printMenu();
        if (!readLine("Enter choice: ", input)) break;  // end of input to exit
        int choice = parseChoice(input);
        std::string name, other, err;
        switch (choice) {
            case 1: facilities.displayAll(); break;
            case 2:
                if (promptName("Enter facility ID: ", name)) facilities.searchById(name);
                break;
            case 3:
                if (promptName("Enter complete facility name: ", name)) facilities.searchByName(name);
                break;
            case 4:
                if (promptName("Enter complete category: ", name)) facilities.searchByCategory(name);
                break;
            case 5: graph.displayGraph(); break;
            case 6: graph.displayCountsAndDegrees(); break;
            case 7:
                if (promptName("Enter starting building: ", name)) graph.bfsReachable(name);
                break;
            case 8:
                if (promptName("Enter starting building: ", name) &&
                    promptName("Enter destination building: ", other))
                    graph.shortestPath(name, other);
                break;
            case 9:
                if (!promptName("Enter new department name: ", name)) break;
                if (departments.isEmpty()) {
                    std::cout << "Tree is empty; '" << name << "' will be the root.\n";
                    other = "";
                } else if (!promptName("Enter parent department name: ", other)) break;
                if (departments.addDepartment(name, other, err))
                    std::cout << "Added department '" << name << "'.\n";
                else
                    std::cout << "Error: " << err << ". Tree unchanged.\n";
                break;
            case 10:
                if (departments.isEmpty()) { std::cout << "No departments are loaded.\n"; break; }
                if (promptName("Enter department name: ", name)) departments.searchAndDisplay(name);
                break;
            case 11: departments.displayHierarchy(); break;
            case 12: departments.displayPreorder(); break;
            case 13: departments.displayPostorder(); break;
            case 14: departments.displayLevelOrder(); break;
            case 15: departments.displayStatistics(); break;
            case 16: facilities.displayCategoryReport(); break;
            case 17: graph.displayConnectivityReport(); break;
            case 0: std::cout << "Goodbye.\n"; return 0;
            default:
                std::cout << "Error: invalid choice '" << input << "'. Enter a number from 0 to 17.\n";
        }
    }
    return 0;
}
 
