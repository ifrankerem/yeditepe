// =====================================================================
//  Tree, Binary Tree and Binary Search Tree - solutions
//  CS211 Data Structures - pointer-based TreeNode (leftChildPtr / rightChildPtr)
//
//  Compile:  g++ -std=c++11 -Wall tree_solutions.cpp -o trees
//  Run:      ./trees
// =====================================================================
#include <iostream>
#include <string>
#include <climits>     // INT_MIN, INT_MAX
#include <algorithm>   // max
using namespace std;

typedef int TreeItemType;

struct TreeNode{
   TreeItemType item;        // data portion
   TreeNode *leftChildPtr;   // pointer to left child
   TreeNode *rightChildPtr;  // pointer to right child
};

// ---------------------------------------------------------------------
// A small pointer-based Queue of TreeNode* (used by levelOrder)
// ---------------------------------------------------------------------
typedef TreeNode* QueueItemType;

class Queue{
public:
   Queue() : frontPtr(NULL), backPtr(NULL) {}
   ~Queue(){ QueueItemType x; while (dequeue(x)); }
   bool isEmpty() const { return frontPtr == NULL; }
   bool enqueue(QueueItemType newItem){
      QueueNode *n = new QueueNode;
      n->item = newItem;
      n->next = NULL;
      if (isEmpty()) frontPtr = n;
      else backPtr->next = n;
      backPtr = n;
      return true;
   }
   bool dequeue(QueueItemType& queueFront){
      if (isEmpty()) return false;
      QueueNode *temp = frontPtr;
      queueFront = temp->item;
      frontPtr = frontPtr->next;
      if (frontPtr == NULL) backPtr = NULL;
      temp->next = NULL;
      delete temp;
      return true;
   }
private:
   struct QueueNode{ QueueItemType item; QueueNode *next; };
   QueueNode *frontPtr, *backPtr;
};


// =====================================================================
//  TREE
// =====================================================================

// Q1 (Classic) - number of nodes
int countNodes(TreeNode *treePtr){
   if (treePtr == NULL)
      return 0;
   int leftCount = countNodes(treePtr->leftChildPtr);
   int rightCount = countNodes(treePtr->rightChildPtr);
   return 1 + leftCount + rightCount;
}

// Q2 (Easy) - height = number of nodes on the longest root-to-leaf path
int height(TreeNode *treePtr){
   if (treePtr == NULL)
      return 0;
   int leftH = height(treePtr->leftChildPtr);
   int rightH = height(treePtr->rightChildPtr);
   return 1 + max(leftH, rightH);
}

// Q3 (Easy) - print level by level using a queue
void levelOrder(TreeNode *treePtr){
   if (treePtr == NULL)
      return;
   Queue aQueue;
   aQueue.enqueue(treePtr);
   TreeNode *cur;
   while (aQueue.dequeue(cur)){
      cout << cur->item << " ";
      if (cur->leftChildPtr != NULL)
         aQueue.enqueue(cur->leftChildPtr);
      if (cur->rightChildPtr != NULL)
         aQueue.enqueue(cur->rightChildPtr);
   }
}

// Q4 (Medium) - is it a full binary tree?
// fullHeight returns the height of a full subtree, or -1 if it is not full.
int fullHeight(TreeNode *treePtr){
   if (treePtr == NULL)
      return 0;
   int leftH = fullHeight(treePtr->leftChildPtr);
   int rightH = fullHeight(treePtr->rightChildPtr);
   if (leftH == -1 || rightH == -1 || leftH != rightH)
      return -1;
   return leftH + 1;
}

bool isFull(TreeNode *root){
   return fullHeight(root) != -1;
}


// =====================================================================
//  BINARY TREE
// =====================================================================

// Q1 (Classic) - traversals
void preorder(TreeNode *treePtr){
   if (treePtr != NULL){
      cout << treePtr->item << " ";
      preorder(treePtr->leftChildPtr);
      preorder(treePtr->rightChildPtr);
   }
}

void inorder(TreeNode *treePtr){
   if (treePtr != NULL){
      inorder(treePtr->leftChildPtr);
      cout << treePtr->item << " ";
      inorder(treePtr->rightChildPtr);
   }
}

void postorder(TreeNode *treePtr){
   if (treePtr != NULL){
      postorder(treePtr->leftChildPtr);
      postorder(treePtr->rightChildPtr);
      cout << treePtr->item << " ";
   }
}

// Q2 (Easy) - number of leaves
int countLeaves(TreeNode *treePtr){
   if (treePtr == NULL)
      return 0;
   TreeNode *L = treePtr->leftChildPtr;
   TreeNode *R = treePtr->rightChildPtr;
   if (L == NULL && R == NULL)
      return 1;
   return countLeaves(L) + countLeaves(R);
}

// Q3 (Easy) - mirror the tree
void invertTree(TreeNode *treePtr){
   if (treePtr != NULL){
      TreeNode *temp = treePtr->leftChildPtr;
      treePtr->leftChildPtr = treePtr->rightChildPtr;
      treePtr->rightChildPtr = temp;
      invertTree(treePtr->leftChildPtr);
      invertTree(treePtr->rightChildPtr);
   }
}

// Q4 (Medium) - is there a root-to-leaf path that adds up to sum?
bool hasPathSum(TreeNode *treePtr, int sum){
   if (treePtr == NULL)
      return false;
   int rest = sum - treePtr->item;
   TreeNode *L = treePtr->leftChildPtr;
   TreeNode *R = treePtr->rightChildPtr;
   if (L == NULL && R == NULL)
      return rest == 0;
   return hasPathSum(L, rest) || hasPathSum(R, rest);
}


// =====================================================================
//  BINARY SEARCH TREE
// =====================================================================

// Q1 (Classic) - search
bool search(TreeNode *root, TreeItemType target){
   TreeNode *cur = root;
   while (cur != NULL){
      if (target == cur->item)
         return true;
      else if (target < cur->item)
         cur = cur->leftChildPtr;
      else
         cur = cur->rightChildPtr;
   }
   return false;
}

// Q2 (Easy) - insert (x is not in the tree yet)
TreeNode *insert(TreeNode *root, TreeItemType x){
   TreeNode *newNode = new TreeNode;
   newNode->item = x;
   newNode->leftChildPtr = NULL;
   newNode->rightChildPtr = NULL;
   if (root == NULL)
      return newNode;
   TreeNode *cur = root;
   while (true){
      if (x < cur->item){
         if (cur->leftChildPtr == NULL){
            cur->leftChildPtr = newNode;
            return root;
         }
         cur = cur->leftChildPtr;
      }
      else{
         if (cur->rightChildPtr == NULL){
            cur->rightChildPtr = newNode;
            return root;
         }
         cur = cur->rightChildPtr;
      }
   }
}

// Q3 (Easy) - lowest common ancestor (p and q are both in the tree)
TreeNode *lowestCommonAncestor(TreeNode *root,
                               TreeItemType p, TreeItemType q){
   TreeNode *cur = root;
   while (cur != NULL){
      if (p < cur->item && q < cur->item)
         cur = cur->leftChildPtr;
      else if (p > cur->item && q > cur->item)
         cur = cur->rightChildPtr;
      else
         return cur;
   }
   return NULL;
}

// Q4 (Medium) - is this binary tree a binary search tree?
bool isBST(TreeNode *treePtr, int low, int high){
   if (treePtr == NULL)
      return true;
   if (treePtr->item <= low || treePtr->item >= high)
      return false;
   return isBST(treePtr->leftChildPtr, low, treePtr->item)
       && isBST(treePtr->rightChildPtr, treePtr->item, high);
}

bool isBST(TreeNode *root){
   return isBST(root, INT_MIN, INT_MAX);
}


// =====================================================================
//  Test helpers (not part of the questions)
// =====================================================================
const int NIL = INT_MIN;   // marks a missing child in level-order input

TreeNode *newTreeNode(TreeItemType x){
   TreeNode *n = new TreeNode;
   n->item = x;
   n->leftChildPtr = n->rightChildPtr = NULL;
   return n;
}

// Builds a tree from level order, e.g. {1, 2, 3, NIL, 4}
TreeNode *buildLevelOrder(const int a[], int n){
   if (n == 0 || a[0] == NIL) return NULL;
   TreeNode *root = newTreeNode(a[0]);
   Queue q;
   q.enqueue(root);
   int i = 1;
   TreeNode *p;
   while (i < n && q.dequeue(p)){
      if (i < n && a[i] != NIL){ p->leftChildPtr = newTreeNode(a[i]); q.enqueue(p->leftChildPtr); }
      i++;
      if (i < n && a[i] != NIL){ p->rightChildPtr = newTreeNode(a[i]); q.enqueue(p->rightChildPtr); }
      i++;
   }
   return root;
}

TreeNode *buildBST(const int keys[], int n){
   TreeNode *root = NULL;
   for (int i = 0; i < n; ++i)
      root = insert(root, keys[i]);
   return root;
}

// postorder, like destroyTree on the slides
void destroyTree(TreeNode *&treePtr){
   if (treePtr != NULL){
      destroyTree(treePtr->leftChildPtr);
      destroyTree(treePtr->rightChildPtr);
      delete treePtr;
      treePtr = NULL;
   }
}

#define N(a) (int)(sizeof(a) / sizeof(a[0]))
const char *tf(bool b){ return b ? "true" : "false"; }

int main(){
   cout << "========== TREE ==========\n";
   int t1[] = {1, 2, 3, 4, 5, NIL, 6};
   int t2[] = {8, 3, 9, 1, 4};
   int t3[] = {1, 2, NIL, 3, NIL, 4};
   TreeNode *a = buildLevelOrder(t1, N(t1));
   TreeNode *b = buildLevelOrder(t2, N(t2));
   TreeNode *c = buildLevelOrder(t3, N(t3));
   cout << "countNodes(1 2 3 4 5 null 6)  = " << countNodes(a) << "   (expected 6)\n";
   cout << "countNodes(8 3 9 1 4)         = " << countNodes(b) << "   (expected 5)\n";
   cout << "height(1 2 3 4 5 null 6)      = " << height(a) << "   (expected 3)\n";
   cout << "height(1 2 null 3 null 4)     = " << height(c) << "   (expected 4)\n";
   cout << "levelOrder(1 2 3 4 5 null 6)  = "; levelOrder(a); cout << "  (expected 1 2 3 4 5 6)\n";

   int f1[] = {1, 2, 3, 4, 5, 6, 7};
   int f2[] = {1, 2, 3, 4, 5};
   TreeNode *full = buildLevelOrder(f1, N(f1));
   TreeNode *notFull = buildLevelOrder(f2, N(f2));
   cout << "isFull(1 2 3 4 5 6 7)         = " << tf(isFull(full)) << "   (expected true)\n";
   cout << "isFull(1 2 3 4 5)             = " << tf(isFull(notFull)) << "  (expected false)\n";

   cout << "\n========== BINARY TREE ==========\n";
   cout << "preorder   = "; preorder(a);  cout << "  (expected 1 2 4 5 3 6)\n";
   cout << "inorder    = "; inorder(a);   cout << "  (expected 4 2 5 1 3 6)\n";
   cout << "postorder  = "; postorder(a); cout << "  (expected 4 5 2 6 3 1)\n";
   cout << "countLeaves(1 2 3 4 5 null 6) = " << countLeaves(a) << "   (expected 3)\n";

   int iv[] = {4, 2, 7, 1, 3, 6, 9};
   TreeNode *inv = buildLevelOrder(iv, N(iv));
   invertTree(inv);
   cout << "invertTree(4 2 7 1 3 6 9), levelOrder = "; levelOrder(inv); cout << "  (expected 4 7 2 9 6 3 1)\n";

   int ps[] = {5, 4, 8, 11, NIL, 13, 6, 7, 2, NIL, NIL, NIL, 1};
   int small[] = {1, 2, 3};
   TreeNode *pst = buildLevelOrder(ps, N(ps));
   TreeNode *sm = buildLevelOrder(small, N(small));
   cout << "hasPathSum(5 4 8 11 ..., 22)  = " << tf(hasPathSum(pst, 22)) << "   (expected true: 5+4+11+2)\n";
   cout << "hasPathSum(1 2 3, 5)          = " << tf(hasPathSum(sm, 5)) << "  (expected false)\n";
   cout << "hasPathSum(1 2 3, 4)          = " << tf(hasPathSum(sm, 4)) << "   (expected true: 1+3)\n";

   cout << "\n========== BINARY SEARCH TREE ==========\n";
   int keys[] = {50, 30, 70, 20, 40, 60, 80};
   TreeNode *bst = buildBST(keys, N(keys));
   cout << "inorder of the BST = "; inorder(bst); cout << " (sorted)\n";
   cout << "search 40 = " << tf(search(bst, 40)) << "   (expected true)\n";
   cout << "search 65 = " << tf(search(bst, 65)) << "  (expected false)\n";
   bst = insert(bst, 45);
   cout << "after insert 45, inorder = "; inorder(bst); cout << "\n";
   cout << "45 is the right child of 40: " << tf(bst->leftChildPtr->rightChildPtr->rightChildPtr->item == 45) << "\n";
   cout << "LCA(20, 40) = " << lowestCommonAncestor(bst, 20, 40)->item << "   (expected 30)\n";
   cout << "LCA(20, 80) = " << lowestCommonAncestor(bst, 20, 80)->item << "   (expected 50)\n";
   cout << "LCA(60, 70) = " << lowestCommonAncestor(bst, 60, 70)->item << "   (expected 70)\n";

   int bad[] = {50, 30, 70, 20, 60, 55, 80};
   TreeNode *notBST = buildLevelOrder(bad, N(bad));
   cout << "isBST(50 30 70 20 40 60 80 + 45) = " << tf(isBST(bst)) << "   (expected true)\n";
   cout << "isBST(50 30 70 20 60 55 80)      = " << tf(isBST(notBST)) << "  (expected false: 60 is right of 30 but left of 50)\n";

   destroyTree(a); destroyTree(b); destroyTree(c); destroyTree(full); destroyTree(notFull);
   destroyTree(inv); destroyTree(pst); destroyTree(sm); destroyTree(bst); destroyTree(notBST);
   return 0;
}
