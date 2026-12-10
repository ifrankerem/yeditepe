#ifndef TREE_H
#define TREE_H

// CSE 211 - Lab practice: Trees, Binary Trees, BSTs and AVL trees.
// The same pointer-based TreeNode as the slides and the tree examples.
// Do not change this file.

#include <climits>
#include <string>

using namespace std;

typedef int TreeItemType;

struct TreeNode {
    TreeItemType item;        // data portion
    TreeNode *leftChildPtr;   // pointer to left child
    TreeNode *rightChildPtr;  // pointer to right child
};

// A small pointer-based Queue of TreeNode* (the same one as in the examples).
// NULL can be enqueued like any other pointer.
typedef TreeNode* QueueItemType;

class Queue {
public:
    Queue() : frontPtr(NULL), backPtr(NULL) {}
    ~Queue() { QueueItemType x; while (dequeue(x)); }
    bool isEmpty() const { return frontPtr == NULL; }
    bool enqueue(QueueItemType newItem) {
        QueueNode *n = new QueueNode;
        n->item = newItem;
        n->next = NULL;
        if (isEmpty()) frontPtr = n;
        else backPtr->next = n;
        backPtr = n;
        return true;
    }
    bool dequeue(QueueItemType& queueFront) {
        if (isEmpty()) return false;
        QueueNode *temp = frontPtr;
        queueFront = temp->item;
        frontPtr = frontPtr->next;
        if (frontPtr == NULL) backPtr = NULL;
        delete temp;
        return true;
    }
private:
    Queue(const Queue&);              // no copies
    Queue& operator=(const Queue&);
    struct QueueNode { QueueItemType item; QueueNode *next; };
    QueueNode *frontPtr, *backPtr;
};

const int NIL = INT_MIN;   // marks a missing child in level-order input

// ====================================================================
//   PROVIDED (TreeProvided.cpp) - ready, you can call them
// ====================================================================
TreeNode *newTreeNode(TreeItemType x);              // a leaf with item x
int countNodes(TreeNode *treePtr);                  // number of nodes
int height(TreeNode *treePtr);                      // empty: 0, one node: 1
bool search(TreeNode *root, TreeItemType target);   // BST search
TreeNode *insert(TreeNode *root, TreeItemType x);   // BST insert, returns root
bool isBST(TreeNode *root);                         // is it a BST?
void destroyTree(TreeNode *&treePtr);               // deletes all, sets NULL

TreeNode *buildLevelOrder(const int a[], int n);    // {1, 2, 3, NIL, 4}
TreeNode *buildBST(const int keys[], int n);        // inserts keys in order
string levelString(TreeNode *root);                 // "1 2 3 # 4"
string inorderString(TreeNode *root);               // "1 2 3 4"
void printTree(TreeNode *root);                     // draws the tree sideways

// ====================================================================
//   QUESTIONS (Tree.cpp) - you write these
// ====================================================================
// Tree
int countAtLevel(TreeNode *root, int level);        // Question 1
int maxWidth(TreeNode *root);                       // Question 2
bool isComplete(TreeNode *root);                    // Question 3
// Binary tree
bool isSameTree(TreeNode *a, TreeNode *b);          // Question 4
bool isSymmetric(TreeNode *root);                   // Question 5
int countOneChild(TreeNode *root);                  // Question 6
// Binary search tree
int kthSmallest(TreeNode *root, int k);             // Question 7
int countInRange(TreeNode *root, int low, int high);// Question 8
TreeNode *deleteNode(TreeNode *root, TreeItemType key);   // Question 9
// AVL tree
bool isAVL(TreeNode *root);                         // Question 10
TreeNode *rotateRight(TreeNode *k2);                // Question 11
TreeNode *rotateLeft(TreeNode *k1);                 // Question 11
TreeNode *avlInsert(TreeNode *root, TreeItemType x);// Question 12

#endif
