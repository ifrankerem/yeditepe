// PROVIDED FUNCTIONS - READY, DO NOT CHANGE
// Most of them are the solutions of the tree examples.
#include "Tree.h"
#include <algorithm>
#include <iostream>
#include <sstream>

TreeNode *newTreeNode(TreeItemType x) {
    TreeNode *n = new TreeNode;
    n->item = x;
    n->leftChildPtr = NULL;
    n->rightChildPtr = NULL;
    return n;
}

int countNodes(TreeNode *treePtr) {
    if (treePtr == NULL)
        return 0;
    return 1 + countNodes(treePtr->leftChildPtr) + countNodes(treePtr->rightChildPtr);
}

int height(TreeNode *treePtr) {
    if (treePtr == NULL)
        return 0;
    return 1 + max(height(treePtr->leftChildPtr), height(treePtr->rightChildPtr));
}

bool search(TreeNode *root, TreeItemType target) {
    TreeNode *cur = root;
    while (cur != NULL) {
        if (target == cur->item)
            return true;
        else if (target < cur->item)
            cur = cur->leftChildPtr;
        else
            cur = cur->rightChildPtr;
    }
    return false;
}

// Like insertItem on the slides. A value that is already in the tree is not added again.
TreeNode *insert(TreeNode *root, TreeItemType x) {
    if (root == NULL)
        return newTreeNode(x);
    if (x < root->item)
        root->leftChildPtr = insert(root->leftChildPtr, x);
    else if (x > root->item)
        root->rightChildPtr = insert(root->rightChildPtr, x);
    return root;
}

static bool isBST(TreeNode *treePtr, long low, long high) {
    if (treePtr == NULL)
        return true;
    if (treePtr->item <= low || treePtr->item >= high)
        return false;
    return isBST(treePtr->leftChildPtr, low, treePtr->item)
        && isBST(treePtr->rightChildPtr, treePtr->item, high);
}

bool isBST(TreeNode *root) {
    return isBST(root, (long)INT_MIN - 1, (long)INT_MAX + 1);
}

// postorder, like destroyTree on the slides
void destroyTree(TreeNode *&treePtr) {
    if (treePtr != NULL) {
        destroyTree(treePtr->leftChildPtr);
        destroyTree(treePtr->rightChildPtr);
        delete treePtr;
        treePtr = NULL;
    }
}

TreeNode *buildLevelOrder(const int a[], int n) {
    if (n == 0 || a[0] == NIL) return NULL;
    TreeNode *root = newTreeNode(a[0]);
    Queue q;
    q.enqueue(root);
    int i = 1;
    TreeNode *p;
    while (i < n && q.dequeue(p)) {
        if (i < n && a[i] != NIL) { p->leftChildPtr = newTreeNode(a[i]); q.enqueue(p->leftChildPtr); }
        i++;
        if (i < n && a[i] != NIL) { p->rightChildPtr = newTreeNode(a[i]); q.enqueue(p->rightChildPtr); }
        i++;
    }
    return root;
}

TreeNode *buildBST(const int keys[], int n) {
    TreeNode *root = NULL;
    for (int i = 0; i < n; ++i)
        root = insert(root, keys[i]);
    return root;
}

// Level order with # for a missing child, the same format as buildLevelOrder.
string levelString(TreeNode *root) {
    string s, pending;
    Queue q;
    q.enqueue(root);
    TreeNode *p;
    while (q.dequeue(p)) {
        if (p == NULL) {
            pending += "# ";
            continue;
        }
        s += pending + to_string(p->item) + " ";
        pending = "";
        q.enqueue(p->leftChildPtr);
        q.enqueue(p->rightChildPtr);
    }
    if (!s.empty()) s.erase(s.size() - 1);
    return s.empty() ? "(empty)" : s;
}

static void inorderTo(TreeNode *p, ostringstream& out) {
    if (p != NULL) {
        inorderTo(p->leftChildPtr, out);
        out << p->item << " ";
        inorderTo(p->rightChildPtr, out);
    }
}

string inorderString(TreeNode *root) {
    ostringstream out;
    inorderTo(root, out);
    string s = out.str();
    if (!s.empty()) s.erase(s.size() - 1);
    return s;
}

// Right subtree on top, root on the left: turn your head to the left to read it.
static void printTree(TreeNode *p, int depth) {
    if (p == NULL) return;
    printTree(p->rightChildPtr, depth + 1);
    cout << string(depth * 6, ' ') << p->item << "\n";
    printTree(p->leftChildPtr, depth + 1);
}

void printTree(TreeNode *root) {
    if (root == NULL) cout << "(empty)\n";
    printTree(root, 0);
}
