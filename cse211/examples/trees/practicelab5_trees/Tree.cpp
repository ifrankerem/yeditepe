// YOUR SOLUTIONS - write the 12 functions below.
// Rules (like the lab):
//   - Only TreeNode pointers, recursion and the given Queue class.
//   - No vector, queue, stack, list, map or set from the STL.
//   - You can call the provided functions in Tree.h (height, countNodes, isBST, ...)
//     and your own answers to earlier questions.
//   - You can add your own helper functions (static ...) in this file.
#include "Tree.h"
#include <algorithm>   // max, min
#include <climits>
#include <cstddef>

// ====================================================================
//   TREE
// ====================================================================

// Question 1
int countAtLevel(TreeNode *root, int level) {

	if(level < 1 || root == NULL)
		return 0;
	if(level == 1)
		return 1;
	else
	{
		int count = countAtLevel(root->rightChildPtr, level - 1);
		int count2 = countAtLevel(root->leftChildPtr, level - 1);
		return count + count2;
	}

	return 0;
	
}

//Question 2
int maxWidth(TreeNode *root) {
	if(root == NULL)
		return 0;
	int h = height(root);
	int max = INT_MIN;
	for(int i = 1 ; i <= h;i++)
	{
		if(max < countAtLevel(root, i))
			max = countAtLevel(root, i);
	}
	return max;
}
// 
// int maxWidth(TreeNode *root) {
// 	if(root == NULL)
// 		return 0;
// 	Queue<TreeNode*> q;
// 	q.enqueue(root);
// 	TreeNode *cur;
// 	int count = INT_MIN;
// 	int a = 0;
// 	while(!q.isEmpty())            // senin enqueue(cur)'un yerine: kuyruk boşalana kadar
//     {
//         int a = q.size();          // kuyrukta şu an SADECE bu satır var
//         if(count < a)              // senin max kontrolün, aynen
//             count = a;
//         for(int i = 0; i < a; i++) // bu satırın a node'unu tek tek çıkar
//         {
//             q.dequeue(cur);
//             if (cur->leftChildPtr != NULL)      // senin çocuk ekleme kısmın, aynen
//                 q.enqueue(cur->leftChildPtr);
//             if (cur->rightChildPtr != NULL)
//                 q.enqueue(cur->rightChildPtr);
//         }
//     }
//     return count;
// }


// Question 3
bool isComplete(TreeNode *root) {

	if(root == NULL)
		return true;

	Queue q;
	TreeNode *cur;
	q.enqueue(root);
	bool flag = true;
	while(q.dequeue(cur))
	{
		if(cur == NULL)
		{
			flag = false;
			continue;
		}
		else
		{
			if(flag == false)
				return flag;
		}
		q.enqueue(cur->leftChildPtr);
		q.enqueue(cur->rightChildPtr);
	}
	
    return true;
}

// ====================================================================
//   BINARY TREE
// ====================================================================

// Question 4
bool isSameTree(TreeNode *a, TreeNode *b) {

	if(a == NULL && b == NULL)
		return true;
	if(a == NULL || b == NULL)
		return false;
	if(a->item != b->item)
		return false;

	bool left = isSameTree(a->leftChildPtr, b->leftChildPtr);
	bool right = isSameTree(a->rightChildPtr, b->rightChildPtr);

    return left && right;
}


bool isMirror(TreeNode *a, TreeNode *b)
{
	if(a == NULL && b == NULL)
		return true;
	if(a != NULL && b == NULL)
		return false;
	if(a == NULL && b != NULL)
		return false;
	if(a->item == b->item)
	{
		bool x = isMirror(a->leftChildPtr, b->rightChildPtr);
		bool y = isMirror(a->rightChildPtr, b->leftChildPtr);
		return x && y;
	}

	return false;
}
// Question 5
bool isSymmetric(TreeNode *root) {

	if(root == NULL)
		return true;
	bool a = isMirror(root->rightChildPtr, root->leftChildPtr);
    return a;
}

// Question 6
int countOneChild(TreeNode *root) {

	if(root == NULL)
		return 0;

	int left = countOneChild(root->leftChildPtr);
	int right = countOneChild(root->rightChildPtr);

	if(root->leftChildPtr == NULL && root->rightChildPtr != NULL)
		return 1 + left + right;
	if(root->leftChildPtr != NULL && root->rightChildPtr == NULL)
		return 1 + left + right;;
	
    return left + right;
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
