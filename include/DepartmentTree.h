// Purpose: Define the department hierarchy and tree operations.
// Module owner: Ademola
// Responsibilities: Department management, tree traversals,
// hierarchy display and department statistics.

#ifndef DEPARTMENT_TREE_H
#define DEPARTMENT_TREE_H
#include "Utils.h"
#include <string>
#include <vector>

// one department, kids stay in the order they got added
struct DepartmentNode {
    std::string name;
    DepartmentNode* parent;
    std::vector<DepartmentNode*> children;
    int depth;
    DepartmentNode(const std::string& n, DepartmentNode* p, int d)
        : name(n), parent(p), depth(d) {}
};

class DepartmentTree {
public:
    DepartmentTree();
    ~DepartmentTree();
    DepartmentTree(const DepartmentTree&) = delete;
    DepartmentTree& operator=(const DepartmentTree&) = delete;

    // adds a department. if the tree is empty it just becomes the root (parent gets ignored)
    // returns false + sets error if the name is blank/duplicate or the parent doesnt exist
    bool addDepartment(const std::string& name, const std::string& parentName,
                       std::string& error);

    // reads departments.txt, warns on bad lines, returns accepted/rejected counts
    LoadCounts load(const std::string& path);

    bool isEmpty() const { return root == nullptr; }
    const DepartmentNode* find(const std::string& name) const;  // ignores caps

    void searchAndDisplay(const std::string& name) const;  // TREE-4
    void displayHierarchy() const;                         // TREE-5
    std::vector<std::string> preorder() const;             // TREE-6
    void displayPreorder() const;
    std::vector<std::string> postorder() const;            // TREE-7
    void displayPostorder() const;
    std::vector<std::string> levelOrder() const;           // TREE-7 (uses a queue)
    void displayLevelOrder() const;
    void displayStatistics() const;                        // TREE-8

private:
    DepartmentNode* root;
    std::vector<DepartmentNode*> nodes;  // every node in the order added, used for searching

    static void destroy(DepartmentNode* n);
    static void printIndented(const DepartmentNode* n);
    static void collectPreorder(const DepartmentNode* n, std::vector<std::string>& out);
    static void collectPostorder(const DepartmentNode* n, std::vector<std::string>& out);
    static void printSequence(const std::string& label, const std::vector<std::string>& seq);
};
#endif
