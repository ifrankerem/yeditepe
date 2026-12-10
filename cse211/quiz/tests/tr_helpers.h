// Helpers for ex39 .. ex50: build trees and print them in level order.
#ifndef TR_HELPERS_H
#define TR_HELPERS_H

#include <climits>
#include <string>
#include <vector>
#include "helpers.h"
#include "../include/tree.h"

const int t_NIL = INT_MIN;   // a missing child in level-order input

// From level order, # = t_NIL: t_tree({1, 2, 3, t_NIL, 4})
inline TreeNode *t_tree(std::initializer_list<int> values) {
    std::vector<int> a(values);
    if (a.empty() || a[0] == t_NIL) return NULL;
    std::vector<TreeNode *> nodes;
    TreeNode *root = new TreeNode{a[0], NULL, NULL};
    nodes.push_back(root);
    size_t parent = 0, i = 1;
    while (i < a.size() && parent < nodes.size()) {
        TreeNode *p = nodes[parent++];
        if (i < a.size() && a[i] != t_NIL) { p->leftChildPtr = new TreeNode{a[i], NULL, NULL}; nodes.push_back(p->leftChildPtr); }
        i++;
        if (i < a.size() && a[i] != t_NIL) { p->rightChildPtr = new TreeNode{a[i], NULL, NULL}; nodes.push_back(p->rightChildPtr); }
        i++;
    }
    return root;
}

// Inserts the keys in this order with the provided BST insert.
inline TreeNode *t_bst(std::initializer_list<int> keys) {
    TreeNode *root = NULL;
    for (int k : keys) root = insert(root, k);
    return root;
}

// "50 30 70 # 40": level order, # for a missing child, trailing # dropped.
// Stops on very big trees so a cycle cannot hang the grader.
inline std::string t_level(TreeNode *root) {
    std::string s, pending;
    std::vector<TreeNode *> q(1, root);
    for (size_t i = 0; i < q.size(); i++) {
        if (q.size() > 20000) return s + "... (cycle?)";
        TreeNode *p = q[i];
        if (p == NULL) { pending += "# "; continue; }
        s += pending + std::to_string(p->item) + " ";
        pending = "";
        q.push_back(p->leftChildPtr);
        q.push_back(p->rightChildPtr);
    }
    if (!s.empty()) s.erase(s.size() - 1);
    return s.empty() ? "(empty)" : s;
}

inline void t_inorderTo(TreeNode *p, std::string& s, int depth) {
    if (p == NULL || depth > 5000) return;
    t_inorderTo(p->leftChildPtr, s, depth + 1);
    s += (s.empty() ? "" : " ") + std::to_string(p->item);
    t_inorderTo(p->rightChildPtr, s, depth + 1);
}

inline std::string t_inorder(TreeNode *root) {
    std::string s;
    t_inorderTo(root, s, 0);
    return s;
}

/*
  A:        1            S (BST, inserted 50 30 70 20 40 60 80 35 45 65):
          /   \                          50
         2     3                      /      \
        / \     \                   30        70
       4   5     6                 /  \      /  \
                                 20    40   60   80
                                      /  \    \
                                     35  45    65
*/
inline TreeNode *t_A() { return t_tree({1, 2, 3, 4, 5, t_NIL, 6}); }
inline TreeNode *t_S() { return t_bst({50, 30, 70, 20, 40, 60, 80, 35, 45, 65}); }

#endif
