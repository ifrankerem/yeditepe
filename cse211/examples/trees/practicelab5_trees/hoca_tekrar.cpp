// The instructor's examples, to write WITHOUT looking at tree_solutions.cpp.
// Write the 6 questions below (in this order), then:
//   g++ -std=c++17 -Wall -g hoca_tekrar.cpp -o hoca_tekrar && ./hoca_tekrar
// Only one question:  ./hoca_tekrar 3
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <climits>
using namespace std;

typedef int TreeItemType;

struct TreeNode {
    TreeItemType item;
    TreeNode *leftChildPtr;
    TreeNode *rightChildPtr;
};

// Provided: a new leaf with item x (like newTreeNode in Tree.h)
TreeNode *newTreeNode(TreeItemType x) {
    TreeNode *n = new TreeNode;
    n->item = x;
    n->leftChildPtr = NULL;
    n->rightChildPtr = NULL;
    return n;
}

// =====================================================================
//  QUESTION 1: search
//  root is a BST. Return true if target is in the tree.
//  Smaller: go left. Bigger: go right. A while loop is enough.
//    S = 50 30 70 20 40 60 80
//    search(S, 40) -> true     search(S, 65) -> false
//    search(empty, 5) -> false
// =====================================================================
bool search(TreeNode *root, TreeItemType target) {
	if(root == NULL)
		return false;
	if(root->item == target)
		return true;
	TreeNode* curr = root;
	while(curr != NULL)
	{
		if(curr->item < target)
			curr = curr->rightChildPtr;
		else if(curr->item == target)
			return true;
		else
			curr = curr->leftChildPtr;
	}
    return false;
}

// =====================================================================
//  QUESTION 2: insert
//  root is a BST and x is not in it. Insert x as a new leaf in the right
//  place and return the root (the root changes only if the tree was empty).
//    insert 50 30 70 20 40 60 80 one by one into an empty tree, then 45:
//    45 becomes the right child of 40.
// =====================================================================
TreeNode *insert(TreeNode *root, TreeItemType x) {

	if(root == NULL)
	{
		root = newTreeNode(x);
		return root;
	}
	TreeNode *curr = root;
	while(curr != NULL)
	{

		if(curr->item > x)
		{
			TreeNode *parent = curr;
			curr = curr->leftChildPtr;
			if(curr == NULL)
			{
				curr = newTreeNode(x);
				parent->leftChildPtr = curr;
				break;
			}
		}
		else
		{
			TreeNode *parent = curr;
			curr = curr->rightChildPtr;
			if(curr == NULL)
			{
				curr = newTreeNode(x);
				parent->rightChildPtr = curr;
				break;
			}
		}


	}
	
    return root;
}

/*
 =====================================================================
  QUESTION 3: isBST
  Is this binary tree a binary search tree?
  TRAP: checking only a node and its two children is NOT enough:
         50
        /  \
      30    70        60 is right of 30 (fine for 30),
     /  \             but it is in 50's LEFT subtree, so it must be < 50.
   20    60           -> false
  Idea: every node must stay between a low and a high limit. Write a
  helper isBST(node, low, high). Going left, the high limit becomes the
  node's item; going right, the low limit becomes the node's item.
  Start with INT_MIN and INT_MAX.
 =====================================================================
*/

bool isBST(TreeNode *treePtr, int low, int high) {
    if (treePtr == NULL)                                  // 1) boş ağaç geçerli
        return true;
    if (treePtr->item <= low || treePtr->item >= high)    // 2) aralığın dışında → BST değil
        return false;
    return isBST(treePtr->leftChildPtr, low, treePtr->item)     // 3) sola: high = item
        && isBST(treePtr->rightChildPtr, treePtr->item, high);  //    sağa: low  = item
}

bool isBST(TreeNode *root) {
	return isBST(root, INT_MIN, INT_MAX);                 // başta aralık sınırsız
}

/*
 =====================================================================
  QUESTION 4: hasPathSum
  Is there a path from the root down to a LEAF whose items add up to sum?
  Carry what is left (sum - item) down, like level - 1 in countAtLevel.
  Decide at a leaf.
         5
        / \
       4   8           hasPathSum(.., 22) -> true  (5 + 4 + 11 + 2)
      /   / \          hasPathSum(.., 26) -> true  (5 + 8 + 13)
     11  13  6         hasPathSum(.., 9)  -> false (5 + 4 stops at 4,
    /  \      \                                     but 4 is not a leaf)
   7    2      1
  empty tree -> false
 =====================================================================
*/
bool hasPathSum(TreeNode *root, int sum) {
    if (root == NULL)                          // no path in an empty tree
        return false;
    int rest = sum - root->item;               // carry what is left down
    TreeNode *L = root->leftChildPtr;
    TreeNode *R = root->rightChildPtr;
    if (L == NULL && R == NULL)                // a leaf: decide here
        return rest == 0;
    return hasPathSum(L, rest) || hasPathSum(R, rest);   // one good side is enough
}

/*
 =====================================================================
  QUESTION 5: invertTree
  Mirror the tree: swap the left and right child of EVERY node.
      4                 4
     / \               / \
    2   7     ->      7   2
   / \ / \           / \ / \
  1  3 6  9         9  6 3  1
 =====================================================================
*/
void invertTree(TreeNode *root) {
    if (root != NULL) {
        TreeNode *temp = root->leftChildPtr;   // swap with temp, like swapping two ints
        root->leftChildPtr = root->rightChildPtr;
        root->rightChildPtr = temp;
        invertTree(root->leftChildPtr);        // then the same for both subtrees
        invertTree(root->rightChildPtr);
    }
}

// =====================================================================
//  QUESTION 6: traversals. Print every item followed by one space.
//      1
//     / \          preorder:  1 2 4 5 3 6
//    2   3         inorder:   4 2 5 1 3 6
//   / \   \        postorder: 4 5 2 6 3 1
//  4   5   6
// =====================================================================
void preorder(TreeNode *root) {
    if (root != NULL) {
        cout << root->item << " ";             // me first
        preorder(root->leftChildPtr);
        preorder(root->rightChildPtr);
    }
}

void inorder(TreeNode *root) {
    if (root != NULL) {
        inorder(root->leftChildPtr);
        cout << root->item << " ";             // me in the middle
        inorder(root->rightChildPtr);
    }
}

void postorder(TreeNode *root) {
    if (root != NULL) {
        postorder(root->leftChildPtr);
        postorder(root->rightChildPtr);
        cout << root->item << " ";             // me last
    }
}


// =====================================================================
//  TESTS - do not change below
// =====================================================================
const int NIL = INT_MIN;
#define N(a) (int)(sizeof(a) / sizeof(a[0]))

static TreeNode *node(int x) { return new TreeNode{x, NULL, NULL}; }

// level order, NIL = missing child (array of pointers instead of a queue)
static TreeNode *build(const int a[], int n) {
    if (n == 0 || a[0] == NIL) return NULL;
    TreeNode **nodes = new TreeNode*[n];
    int count = 0, parent = 0, i = 1;
    nodes[count++] = node(a[0]);
    while (i < n && parent < count) {
        TreeNode *p = nodes[parent++];
        if (i < n && a[i] != NIL) { p->leftChildPtr = node(a[i]); nodes[count++] = p->leftChildPtr; }
        i++;
        if (i < n && a[i] != NIL) { p->rightChildPtr = node(a[i]); nodes[count++] = p->rightChildPtr; }
        i++;
    }
    TreeNode *root = nodes[0];
    delete[] nodes;
    return root;
}

static void destroy(TreeNode *t) {
    if (t) { destroy(t->leftChildPtr); destroy(t->rightChildPtr); delete t; }
}

// level order as text, # for a missing child
static string level(TreeNode *root) {
    if (!root) return "(empty)";
    TreeNode *q[1000]; int head = 0, tail = 0;
    string s, pending;
    q[tail++] = root;
    while (head < tail && tail < 990) {
        TreeNode *p = q[head++];
        if (!p) { pending += "# "; continue; }
        s += pending + to_string(p->item) + " ";
        pending = "";
        q[tail++] = p->leftChildPtr;
        q[tail++] = p->rightChildPtr;
    }
    s.pop_back();
    return s;
}

static string captured(void (*f)(TreeNode *), TreeNode *t) {
    ostringstream out;
    streambuf *old = cout.rdbuf(out.rdbuf());
    f(t);
    cout.rdbuf(old);
    return out.str();
}

static int passed = 0, total = 0;
static void start(const string& name) { cout << "  " << name << " ... " << flush; }
static void check(bool ok, const string& got, const string& expected) {
    total++;
    if (ok) { passed++; cout << "PASS\n"; }
    else cout << "FAIL\n      expected: " << expected << "\n      got:      " << got << "\n";
}
#define CHECK_BOOL(name, call, expected) do { start(name); bool g_ = (call); \
    check(g_ == (expected), g_ ? "true" : "false", (expected) ? "true" : "false"); } while (0)
#define CHECK_STR(name, call, expected) do { start(name); string g_ = (call); \
    check(g_ == (expected), g_, expected); } while (0)

int main(int argc, char *argv[]) {
    int only = argc > 1 ? atoi(argv[1]) : 0;
    int s7[] = {50, 30, 70, 20, 40, 60, 80};

    if (!only || only == 1) {
        cout << "\nQuestion 1: search\n";
        TreeNode *s = build(s7, 7);
        CHECK_BOOL("search(S, 40)", search(s, 40), true);
        CHECK_BOOL("search(S, 50) (the root)", search(s, 50), true);
        CHECK_BOOL("search(S, 80)", search(s, 80), true);
        CHECK_BOOL("search(S, 65)", search(s, 65), false);
        CHECK_BOOL("search(S, 10)", search(s, 10), false);
        CHECK_BOOL("search(empty, 5)", search(NULL, 5), false);
        destroy(s);
    }
    if (!only || only == 2) {
        cout << "\nQuestion 2: insert\n";
        TreeNode *t = NULL;
        start("insert into an empty tree");
        t = insert(t, 50);
        check(level(t) == "50", level(t), "50");
        int keys[] = {30, 70, 20, 40, 60, 80};
        start("insert 50 30 70 20 40 60 80");
        for (int i = 0; i < N(keys); i++) t = insert(t, keys[i]);
        check(level(t) == "50 30 70 20 40 60 80", level(t), "50 30 70 20 40 60 80");
        start("then insert 45 (right child of 40)");
        t = insert(t, 45);
        check(level(t) == "50 30 70 20 40 60 80 # # # 45", level(t), "50 30 70 20 40 60 80 # # # 45");
        start("then insert 10 and 65");
        t = insert(t, 10); t = insert(t, 65);
        check(level(t) == "50 30 70 20 40 60 80 10 # # 45 # 65", level(t), "50 30 70 20 40 60 80 10 # # 45 # 65");
        destroy(t);
        int c[] = {1, 2, 3};
        t = NULL;
        start("insert 1 2 3 (a chain to the right)");
        for (int i = 0; i < 3; i++) t = insert(t, c[i]);
        check(level(t) == "1 # 2 # 3", level(t), "1 # 2 # 3");
        destroy(t);
    }
    if (!only || only == 3) {
        cout << "\nQuestion 3: isBST\n";
        int bad[] = {50, 30, 70, 20, 60};
        int bad2[] = {50, 30, 70, NIL, NIL, 40, 80};   // 40 is right of 50
        int notBst[] = {1, 2, 3};
        int one[] = {7};
        TreeNode *a = build(s7, 7), *b = build(bad, 5), *c = build(bad2, 7), *d = build(notBst, 3), *e = build(one, 1);
        CHECK_BOOL("50 30 70 20 40 60 80", isBST(a), true);
        CHECK_BOOL("50 30 70 20 60 (60 is in 50's left subtree)", isBST(b), false);
        CHECK_BOOL("50 30 70 # # 40 80 (40 is in 50's right subtree)", isBST(c), false);
        CHECK_BOOL("1 2 3", isBST(d), false);
        CHECK_BOOL("one node", isBST(e), true);
        CHECK_BOOL("empty tree", isBST(NULL), true);
        destroy(a); destroy(b); destroy(c); destroy(d); destroy(e);
    }
    if (!only || only == 4) {
        cout << "\nQuestion 4: hasPathSum\n";
        int ps[] = {5, 4, 8, 11, NIL, 13, 6, 7, 2, NIL, NIL, NIL, 1};
        int small[] = {1, 2, 3};
        int one[] = {7};
        TreeNode *p = build(ps, N(ps)), *s = build(small, 3), *o = build(one, 1);
        CHECK_BOOL("22 (5+4+11+2)", hasPathSum(p, 22), true);
        CHECK_BOOL("26 (5+8+13)", hasPathSum(p, 26), true);
        CHECK_BOOL("20 (5+8+6+1)", hasPathSum(p, 20), true);
        CHECK_BOOL("27 (5+4+11+7)", hasPathSum(p, 27), true);
        CHECK_BOOL("9 (5+4, but 4 is not a leaf)", hasPathSum(p, 9), false);
        CHECK_BOOL("19 (5+8+6, but 6 is not a leaf)", hasPathSum(p, 19), false);
        CHECK_BOOL("1 2 3, sum 4 (1+3)", hasPathSum(s, 4), true);
        CHECK_BOOL("1 2 3, sum 5", hasPathSum(s, 5), false);
        CHECK_BOOL("one node 7, sum 7", hasPathSum(o, 7), true);
        CHECK_BOOL("empty tree, sum 0", hasPathSum(NULL, 0), false);
        destroy(p); destroy(s); destroy(o);
    }
    if (!only || only == 5) {
        cout << "\nQuestion 5: invertTree\n";
        int iv[] = {4, 2, 7, 1, 3, 6, 9};
        int lop[] = {1, 2, NIL, 3};
        TreeNode *t = build(iv, 7), *l = build(lop, 4);
        start("4 2 7 1 3 6 9");
        invertTree(t);
        check(level(t) == "4 7 2 9 6 3 1", level(t), "4 7 2 9 6 3 1");
        start("1 2 # 3 (all left)");
        invertTree(l);
        check(level(l) == "1 # 2 # 3", level(l), "1 # 2 # 3");
        start("empty tree (must not crash)");
        invertTree(NULL);
        check(true, "", "");
        destroy(t); destroy(l);
    }
    if (!only || only == 6) {
        cout << "\nQuestion 6: traversals\n";
        int a[] = {1, 2, 3, 4, 5, NIL, 6};
        TreeNode *t = build(a, 7);
        CHECK_STR("preorder", captured(preorder, t), "1 2 4 5 3 6 ");
        CHECK_STR("inorder", captured(inorder, t), "4 2 5 1 3 6 ");
        CHECK_STR("postorder", captured(postorder, t), "4 5 2 6 3 1 ");
        TreeNode *s = build(s7, 7);
        CHECK_STR("inorder of a BST is sorted", captured(inorder, s), "20 30 40 50 60 70 80 ");
        CHECK_STR("preorder of empty", captured(preorder, NULL), "");
        destroy(t); destroy(s);
    }
    cout << "\n" << passed << "/" << total << " tests passed.\n";
    return 0;
}
