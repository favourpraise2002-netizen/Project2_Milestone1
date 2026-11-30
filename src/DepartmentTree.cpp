// Purpose: Implement the department hierarchy and tree operations.
// Module owner: Ademola
// Responsibilities: Department loading, insertion, searching,
// tree traversals, statistics and memory cleanup.

#include "DepartmentTree.h"
#include <fstream>
#include <iostream>
#include <queue>

// starts out empty
DepartmentTree::DepartmentTree() : root(nullptr) {}

// cleans up all the nodes
DepartmentTree::~DepartmentTree() { destroy(root); }

// deletes the kids first then the node itself
void DepartmentTree::destroy(DepartmentNode* n) {
    if (!n) return;
    for (size_t i = 0; i < n->children.size(); ++i) destroy(n->children[i]);
    delete n;
}

// finds a department by name (ignores caps), nullptr if its not there
const DepartmentNode* DepartmentTree::find(const std::string& name) const {
    std::string key = trim(name);
    for (size_t i = 0; i < nodes.size(); ++i)
        if (upper(nodes[i]->name) == upper(key)) return nodes[i];
    return nullptr;
}

// adds a department: root if the tree is empty, otherwise under a parent that already exists
bool DepartmentTree::addDepartment(const std::string& rawName, const std::string& rawParent,
                                   std::string& error) {
    std::string name = trim(rawName);
    std::string parentName = trim(rawParent);
    if (name.empty()) { error = "department name is empty"; return false; }
    if (find(name)) { error = "duplicate department name '" + name + "'"; return false; }

    if (root == nullptr) {
        root = new DepartmentNode(name, nullptr, 0);
        nodes.push_back(root);
        return true;
    }
    if (parentName.empty()) { error = "parent name is empty"; return false; }
    const DepartmentNode* p = find(parentName);
    if (!p) { error = "unknown parent '" + parentName + "'"; return false; }

    DepartmentNode* parent = const_cast<DepartmentNode*>(p);
    DepartmentNode* child = new DepartmentNode(name, parent, parent->depth + 1);
    parent->children.push_back(child);
    nodes.push_back(child);
    return true;
}

// reads departments.txt, each line is DepartmentName|ParentName and the root has to say NONE
LoadCounts DepartmentTree::load(const std::string& path) {
    LoadCounts counts;
    std::ifstream in(path.c_str());
    if (!in.is_open()) {
        std::cout << "ERROR: cannot open " << path << "; treating as empty.\n";
        return counts;
    }
    std::string line;
    std::size_t lineNo = 0;
    while (std::getline(in, line)) {
        ++lineNo;
        if (ignoreLine(line)) continue;
        std::vector<std::string> f = splitFields(line, '|');
        for (size_t i = 0; i < f.size(); ++i) f[i] = trim(f[i]);
        std::string reason;
        if (f.size() != 2) {
            reason = "expected 2 fields, found " + std::to_string(f.size());
        } else if (f[0].empty() || f[1].empty()) {
            reason = "empty required field";
        } else if (root == nullptr) {
            if (upper(f[1]) != "NONE")
                reason = "first department (root) must have parent NONE";
            else
                addDepartment(f[0], "", reason);  // reason stays empty if it worked
        } else {
            addDepartment(f[0], f[1], reason);
        }
        if (reason.empty()) ++counts.accepted;
        else { ++counts.rejected; warnRecord(path, lineNo, reason); }
    }
    return counts;
}

// shows name, parent, how many kids, and depth
void DepartmentTree::searchAndDisplay(const std::string& name) const {
    const DepartmentNode* n = find(name);
    if (!n) { std::cout << "Department '" << trim(name) << "' not found.\n"; return; }
    std::cout << "Department: " << n->name << "\n"
              << "Parent: " << (n->parent ? n->parent->name : "None") << "\n"
              << "Direct children: " << n->children.size() << "\n"
              << "Depth: " << n->depth << "\n";
}

// prints the node then its kids, 4 spaces per depth level
void DepartmentTree::printIndented(const DepartmentNode* n) {
    std::cout << std::string(4 * n->depth, ' ') << n->name << "\n";
    for (size_t i = 0; i < n->children.size(); ++i) printIndented(n->children[i]);
}

// prints the whole indented tree
void DepartmentTree::displayHierarchy() const {
    if (!root) { std::cout << "No departments are loaded.\n"; return; }
    printIndented(root);
}

// preorder: node first, then each kid left to right
void DepartmentTree::collectPreorder(const DepartmentNode* n, std::vector<std::string>& out) {
    out.push_back(n->name);
    for (size_t i = 0; i < n->children.size(); ++i) collectPreorder(n->children[i], out);
}

// gives back the preorder list
std::vector<std::string> DepartmentTree::preorder() const {
    std::vector<std::string> out;
    if (root) collectPreorder(root, out);
    return out;
}

// prints a traversal list on one line, no indent
void DepartmentTree::printSequence(const std::string& label, const std::vector<std::string>& seq) {
    if (seq.empty()) { std::cout << "No departments are loaded.\n"; return; }
    std::cout << label << ": ";
    for (size_t i = 0; i < seq.size(); ++i) std::cout << (i ? " -> " : "") << seq[i];
    std::cout << "\n";
}

// prints preorder
void DepartmentTree::displayPreorder() const { printSequence("Preorder", preorder()); }

// postorder: kids first, then the node
void DepartmentTree::collectPostorder(const DepartmentNode* n, std::vector<std::string>& out) {
    for (size_t i = 0; i < n->children.size(); ++i) collectPostorder(n->children[i], out);
    out.push_back(n->name);
}

// gives back the postorder list
std::vector<std::string> DepartmentTree::postorder() const {
    std::vector<std::string> out;
    if (root) collectPostorder(root, out);
    return out;
}

// prints postorder
void DepartmentTree::displayPostorder() const { printSequence("Postorder", postorder()); }

// level-order, uses a queue and goes row by row (siblings stay in added order)
std::vector<std::string> DepartmentTree::levelOrder() const {
    std::vector<std::string> out;
    if (!root) return out;
    std::queue<const DepartmentNode*> q;
    q.push(root);
    while (!q.empty()) {
        const DepartmentNode* n = q.front();
        q.pop();
        out.push_back(n->name);
        for (size_t i = 0; i < n->children.size(); ++i) q.push(n->children[i]);
    }
    return out;
}

// prints level-order
void DepartmentTree::displayLevelOrder() const { printSequence("Level-order", levelOrder()); }

// shows total, leaves, height (N/A if empty), and the most kids any one department has
void DepartmentTree::displayStatistics() const {
    if (!root) {
        std::cout << "No departments are loaded.\n"
                  << "Total departments: 0\nLeaf departments: 0\nTree height: N/A\n"
                  << "Max children of any department: 0\n";
        return;
    }
    int leaves = 0, height = 0;
    size_t maxChildren = 0;
    for (size_t i = 0; i < nodes.size(); ++i) {
        if (nodes[i]->children.empty()) ++leaves;
        if (nodes[i]->children.size() > maxChildren) maxChildren = nodes[i]->children.size();
        if (nodes[i]->depth > height) height = nodes[i]->depth;
    }
    std::cout << "Total departments: " << nodes.size() << "\n"
              << "Leaf departments: " << leaves << "\n"
              << "Tree height: " << height << "\n"
              << "Max children of any department: " << maxChildren << "\n";
}
