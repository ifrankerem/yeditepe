// SOLUTION - try on your own first!
// Copy it over ../Tree.cpp only to compare.
#include "Tree.h"
#include <algorithm>

// ====================================================================
//   TREE
// ====================================================================

// Question 1: the nodes at level L are the nodes at level L-1 of the subtrees.
int countAtLevel(TreeNode *root, int level) {
    if (root == NULL || level < 1)
        return 0;
    if (level == 1)
        return 1;
    return countAtLevel(root->leftChildPtr, level - 1)
         + countAtLevel(root->rightChildPtr, level - 1);
}

// Question 2: every level from 1 to the height, keep the largest count.
int maxWidth(TreeNode *root) {
    int h = height(root);
    int best = 0;
    for (int level = 1; level <= h; level++) {
        int c = countAtLevel(root, level);
        if (c > best)
            best = c;
    }
    return best;
}

// Question 3: level order, NULL children are enqueued too.
// After the first NULL, every pointer that comes out must be NULL.
bool isComplete(TreeNode *root) {
    Queue q;
    q.enqueue(root);
    bool seenNull = false;
    TreeNode *cur;
    while (q.dequeue(cur)) {
        if (cur == NULL)
            seenNull = true;
        else {
            if (seenNull)
                return false;
            q.enqueue(cur->leftChildPtr);
            q.enqueue(cur->rightChildPtr);
        }
    }
    return true;
}

// ====================================================================
//   BINARY TREE
// ====================================================================

// Question 4
bool isSameTree(TreeNode *a, TreeNode *b) {
    if (a == NULL && b == NULL)
        return true;
    if (a == NULL || b == NULL)
        return false;
    return a->item == b->item
        && isSameTree(a->leftChildPtr, b->leftChildPtr)
        && isSameTree(a->rightChildPtr, b->rightChildPtr);
}

// Question 5: a is the mirror of b
static bool isMirror(TreeNode *a, TreeNode *b) {
    if (a == NULL && b == NULL)
        return true;
    if (a == NULL || b == NULL)
        return false;
    return a->item == b->item
        && isMirror(a->leftChildPtr, b->rightChildPtr)
        && isMirror(a->rightChildPtr, b->leftChildPtr);
}

bool isSymmetric(TreeNode *root) {
    if (root == NULL)
        return true;
    return isMirror(root->leftChildPtr, root->rightChildPtr);
}

// Question 6
int countOneChild(TreeNode *root) {
    if (root == NULL)
        return 0;
    TreeNode *L = root->leftChildPtr;
    TreeNode *R = root->rightChildPtr;
    int me = ((L == NULL) != (R == NULL)) ? 1 : 0;
    return me + countOneChild(L) + countOneChild(R);
}

// ====================================================================
//   BINARY SEARCH TREE
// ====================================================================

// Question 7: the left subtree holds the leftCount smallest values.
int kthSmallest(TreeNode *root, int k) {
    TreeNode *cur = root;
    while (cur != NULL) {
        int leftCount = countNodes(cur->leftChildPtr);
        if (k == leftCount + 1)
            return cur->item;
        else if (k <= leftCount)
            cur = cur->leftChildPtr;
        else {
            k = k - leftCount - 1;
            cur = cur->rightChildPtr;
        }
    }
    return -1;   // k < 1 or k > number of nodes
}

// Question 8: skip a subtree when it cannot hold a value in [low, high].
int countInRange(TreeNode *root, int low, int high) {
    if (root == NULL)
        return 0;
    if (root->item < low)
        return countInRange(root->rightChildPtr, low, high);
    if (root->item > high)
        return countInRange(root->leftChildPtr, low, high);
    return 1 + countInRange(root->leftChildPtr, low, high)
             + countInRange(root->rightChildPtr, low, high);
}

// Question 9: the three cases of the slides, the inorder successor for case 3.
TreeNode *deleteNode(TreeNode *root, TreeItemType key) {
    if (root == NULL)
        return NULL;                                   // not found
    if (key < root->item) {
        root->leftChildPtr = deleteNode(root->leftChildPtr, key);
        return root;
    }
    if (key > root->item) {
        root->rightChildPtr = deleteNode(root->rightChildPtr, key);
        return root;
    }
    // found: root is the node to delete
    if (root->leftChildPtr == NULL) {                  // leaf or only a right child
        TreeNode *child = root->rightChildPtr;
        delete root;
        return child;
    }
    if (root->rightChildPtr == NULL) {                 // only a left child
        TreeNode *child = root->leftChildPtr;
        delete root;
        return child;
    }
    TreeNode *succ = root->rightChildPtr;              // two children
    while (succ->leftChildPtr != NULL)
        succ = succ->leftChildPtr;
    root->item = succ->item;
    root->rightChildPtr = deleteNode(root->rightChildPtr, succ->item);
    return root;
}

// ====================================================================
//   AVL TREE
// ====================================================================

// Question 10: balanced returns the height, or -1 when a node is not balanced.
static int balancedHeight(TreeNode *p) {
    if (p == NULL)
        return 0;
    int lh = balancedHeight(p->leftChildPtr);
    int rh = balancedHeight(p->rightChildPtr);
    if (lh == -1 || rh == -1 || lh - rh > 1 || rh - lh > 1)
        return -1;
    return 1 + max(lh, rh);
}

bool isAVL(TreeNode *root) {
    return isBST(root) && balancedHeight(root) != -1;
}

// Question 11: child becomes parent.
TreeNode *rotateRight(TreeNode *k2) {
    if (k2 == NULL || k2->leftChildPtr == NULL)
        return k2;
    TreeNode *k1 = k2->leftChildPtr;
    k2->leftChildPtr = k1->rightChildPtr;
    k1->rightChildPtr = k2;
    return k1;
}

TreeNode *rotateLeft(TreeNode *k1) {
    if (k1 == NULL || k1->rightChildPtr == NULL)
        return k1;
    TreeNode *k2 = k1->rightChildPtr;
    k1->rightChildPtr = k2->leftChildPtr;
    k2->leftChildPtr = k1;
    return k2;
}

// Question 12: BST insert, then fix the first unbalanced node on the way back up.
TreeNode *avlInsert(TreeNode *root, TreeItemType x) {
    if (root == NULL)
        return newTreeNode(x);
    if (x < root->item)
        root->leftChildPtr = avlInsert(root->leftChildPtr, x);
    else if (x > root->item)
        root->rightChildPtr = avlInsert(root->rightChildPtr, x);
    else
        return root;                                   // already in the tree

    int balance = height(root->leftChildPtr) - height(root->rightChildPtr);
    if (balance > 1) {                                 // left side too tall
        if (x > root->leftChildPtr->item)              // inside: left-right
            root->leftChildPtr = rotateLeft(root->leftChildPtr);
        return rotateRight(root);
    }
    if (balance < -1) {                                // right side too tall
        if (x < root->rightChildPtr->item)             // inside: right-left
            root->rightChildPtr = rotateRight(root->rightChildPtr);
        return rotateLeft(root);
    }
    return root;
}
