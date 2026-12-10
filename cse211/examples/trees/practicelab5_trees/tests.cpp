// Tests for questions 1-12.
// Run with: make test   (or make test Q=1 ... Q=12 for one question)
// DO NOT CHANGE THIS FILE.
#include "Tree.h"
#include <cstdlib>
#include <iostream>
#include <string>

static int passed = 0, total = 0;
static int qPassed = 0, qTotal = 0;   // tests of the current question

#define N(a) (int)(sizeof(a) / sizeof(a[0]))

// The name is printed first: if the program crashes, the last name is the test that crashed.
static void start(const string& name) { cout << "  " << name << " ... " << flush; }

static void finish(bool ok, const string& got = "", const string& expected = "") {
    ++total; ++qTotal;
    if (ok) { ++passed; ++qPassed; cout << "PASS\n"; return; }
    cout << "FAIL\n";
    if (!expected.empty())
        cout << "      expected: " << expected << "\n      got:      " << got << "\n";
}

// Macros, so the test name is printed BEFORE your function runs.
#define checkInt(name, call, expected) do { start(name); int g_ = (call); int e_ = (expected); \
    finish(g_ == e_, to_string(g_), to_string(e_)); } while (0)
#define checkBool(name, call, expected) do { start(name); bool g_ = (call); bool e_ = (expected); \
    finish(g_ == e_, g_ ? "true" : "false", e_ ? "true" : "false"); } while (0)
#define checkStr(name, call, expected) do { start(name); string g_ = (call); string e_ = (expected); \
    finish(g_ == e_, g_, e_); } while (0)

// ---------------- trees used by the tests ----------------
/*
 A:        1            S (BST):           50
         /   \                          /      \
        2     3                       30        70
       / \     \                     /  \      /  \
      4   5     6                  20    40   60   80
                                        /  \    \
                                       35  45    65
*/
static const int A_[]     = { 1, 2, 3, 4, 5, NIL, 6 };
static const int S_[]     = { 50, 30, 70, 20, 40, 60, 80, 35, 45, 65 };   // insert order
static const int FULL_[]  = { 1, 2, 3, 4, 5, 6, 7 };
static const int COMP6_[] = { 1, 2, 3, 4, 5, 6 };
static const int CHAIN_[] = { 1, 2, NIL, 3, NIL, 4 };   // 1 - 2 - 3 - 4, all left children
static const int ZIG_[]   = { 1, NIL, 2, 3 };           // 1 -> right 2 -> left 3
static const int SLIDE_[] = { 50, 40, 60, 30, 45, 70, 42 };   // deletion slides (insert order)

static TreeNode *lv(const int a[], int n) { return buildLevelOrder(a, n); }
static TreeNode *bst(const int a[], int n) { return buildBST(a, n); }
#define LV(a) lv(a, N(a))
#define BST(a) bst(a, N(a))

// ---------------- Question 1 ----------------
static void testQ1() {
    TreeNode *a = LV(A_), *s = BST(S_), *c = LV(CHAIN_);
    checkInt("A level 1", countAtLevel(a, 1), 1);
    checkInt("A level 2", countAtLevel(a, 2), 2);
    checkInt("A level 3", countAtLevel(a, 3), 3);
    checkInt("A level 4 (below the leaves)", countAtLevel(a, 4), 0);
    checkInt("A level 0 (no such level)", countAtLevel(a, 0), 0);
    checkInt("A level -3", countAtLevel(a, -3), 0);
    checkInt("S level 3", countAtLevel(s, 3), 4);
    checkInt("S level 4", countAtLevel(s, 4), 3);
    checkInt("chain level 4", countAtLevel(c, 4), 1);
    checkInt("empty tree level 1", countAtLevel(NULL, 1), 0);
    destroyTree(a); destroyTree(s); destroyTree(c);
}

// ---------------- Question 2 ----------------
static void testQ2() {
    TreeNode *a = LV(A_), *s = BST(S_), *f = LV(FULL_), *c = LV(CHAIN_);
    TreeNode *one = newTreeNode(7);
    checkInt("A", maxWidth(a), 3);
    checkInt("S (widest level is not the last one)", maxWidth(s), 4);
    checkInt("full tree of height 3", maxWidth(f), 4);
    checkInt("chain", maxWidth(c), 1);
    checkInt("one node", maxWidth(one), 1);
    checkInt("empty tree", maxWidth(NULL), 0);
    destroyTree(a); destroyTree(s); destroyTree(f); destroyTree(c); destroyTree(one);
}

// ---------------- Question 3 ----------------
static void testQ3() {
    struct Case { const char *name; int a[8]; int n; bool expected; };
    Case cases[] = {
        { "1 2 3 4 5 6 7 (full)",          { 1, 2, 3, 4, 5, 6, 7 }, 7, true },
        { "1 2 3 4 5 6",                   { 1, 2, 3, 4, 5, 6 },    6, true },
        { "1 2 3 4",                       { 1, 2, 3, 4 },          4, true },
        { "1 2",                           { 1, 2 },                2, true },
        { "1 2 3 4 5 # 6 (A, gap)",        { 1, 2, 3, 4, 5, NIL, 6 }, 7, false },
        { "1 2 3 # 4 (right child alone)", { 1, 2, 3, NIL, 4 },     5, false },
        { "1 # 2",                         { 1, NIL, 2 },           3, false },
        { "1 2 3 4 # 5 (gap in last level)", { 1, 2, 3, 4, NIL, 5 }, 6, false },
        { "1 2 # 3 (level 3 under a level 2 gap)", { 1, 2, NIL, 3 }, 4, false },
    };
    for (int i = 0; i < N(cases); i++) {
        TreeNode *t = lv(cases[i].a, cases[i].n);
        checkBool(cases[i].name, isComplete(t), cases[i].expected);
        destroyTree(t);
    }
    TreeNode *one = newTreeNode(1);
    checkBool("one node", isComplete(one), true);
    checkBool("empty tree", isComplete(NULL), true);
    destroyTree(one);
}

// ---------------- Question 4 ----------------
static void testQ4() {
    int a2[] = { 1, 2, 3, 4, 5, NIL, 6 };
    int b[] = { 1, 2, 3, 4, 5, 6 };          // same values, 6 on the other side
    int x[] = { 1, 2, 3 }, y[] = { 1, 2, 4 };
    int l[] = { 1, 2 }, r[] = { 1, NIL, 2 };
    TreeNode *A1 = LV(A_), *A2 = LV(a2), *B = LV(b), *X = LV(x), *Y = LV(y), *L = LV(l), *R = LV(r);
    TreeNode *one = newTreeNode(1);
    checkBool("A and a copy of A", isSameTree(A1, A2), true);
    checkBool("A and itself", isSameTree(A1, A1), true);
    checkBool("6 is a right child vs a left child", isSameTree(A1, B), false);
    checkBool("1 2 3 vs 1 2 4 (one value differs)", isSameTree(X, Y), false);
    checkBool("1 2 vs 1 # 2 (same values, other side)", isSameTree(L, R), false);
    checkBool("both empty", isSameTree(NULL, NULL), true);
    checkBool("empty vs one node", isSameTree(NULL, one), false);
    checkBool("one node vs empty", isSameTree(one, NULL), false);
    TreeNode *t[] = { A1, A2, B, X, Y, L, R, one };
    for (int i = 0; i < N(t); i++) destroyTree(t[i]);
}

// ---------------- Question 5 ----------------
static void testQ5() {
    struct Case { const char *name; int a[8]; int n; bool expected; };
    Case cases[] = {
        { "1 2 2 3 4 4 3",          { 1, 2, 2, 3, 4, 4, 3 },       7, true },
        { "1 2 2 3 # # 3",          { 1, 2, 2, 3, NIL, NIL, 3 },   7, true },
        { "1 2 2 # 3 # 3",          { 1, 2, 2, NIL, 3, NIL, 3 },   7, false },
        { "1 2 2 3 4 3 4 (same shape, values not mirrored)", { 1, 2, 2, 3, 4, 3, 4 }, 7, false },
        { "1 2 2 3 4 5 3 (outside pair ok, inside 4 vs 5)", { 1, 2, 2, 3, 4, 5, 3 }, 7, false },
        { "1 2 2 3 4 4 5 (inside pair ok, outside 3 vs 5)", { 1, 2, 2, 3, 4, 4, 5 }, 7, false },
        { "1 2 3",                  { 1, 2, 3 },                   3, false },
        { "1 2 (one child)",        { 1, 2 },                      2, false },
        { "5 (one node)",           { 5 },                         1, true },
    };
    for (int i = 0; i < N(cases); i++) {
        TreeNode *t = lv(cases[i].a, cases[i].n);
        checkBool(cases[i].name, isSymmetric(t), cases[i].expected);
        destroyTree(t);
    }
    checkBool("empty tree", isSymmetric(NULL), true);
}

// ---------------- Question 6 ----------------
static void testQ6() {
    TreeNode *a = LV(A_), *s = BST(S_), *f = LV(FULL_), *c = LV(CHAIN_), *z = LV(ZIG_);
    TreeNode *one = newTreeNode(1);
    checkInt("A (only 3)", countOneChild(a), 1);
    checkInt("S (only 60)", countOneChild(s), 1);
    checkInt("full tree", countOneChild(f), 0);
    checkInt("chain 1-2-3-4", countOneChild(c), 3);
    checkInt("1 # 2 3 (right, then left)", countOneChild(z), 2);
    checkInt("one node", countOneChild(one), 0);
    checkInt("empty tree", countOneChild(NULL), 0);
    destroyTree(a); destroyTree(s); destroyTree(f); destroyTree(c); destroyTree(z); destroyTree(one);
}

// ---------------- Question 7 ----------------
static void testQ7() {
    TreeNode *s = BST(S_);   // inorder: 20 30 35 40 45 50 60 65 70 80
    checkInt("S k=1 (smallest)", kthSmallest(s, 1), 20);
    checkInt("S k=3", kthSmallest(s, 3), 35);
    checkInt("S k=6 (the root)", kthSmallest(s, 6), 50);
    checkInt("S k=8", kthSmallest(s, 8), 65);
    checkInt("S k=10 (largest)", kthSmallest(s, 10), 80);
    checkInt("S k=11 (too big)", kthSmallest(s, 11), -1);
    checkInt("S k=0", kthSmallest(s, 0), -1);
    checkInt("empty tree k=1", kthSmallest(NULL, 1), -1);
    checkStr("S is unchanged", levelString(s), "50 30 70 20 40 60 80 # # 35 45 # 65");
    destroyTree(s);
}

// ---------------- Question 8 ----------------
static void testQ8() {
    TreeNode *s = BST(S_);
    checkInt("S [35, 65]", countInRange(s, 35, 65), 6);
    checkInt("S [0, 100] (everything)", countInRange(s, 0, 100), 10);
    checkInt("S [51, 59] (nothing)", countInRange(s, 51, 59), 0);
    checkInt("S [80, 80] (one value)", countInRange(s, 80, 80), 1);
    checkInt("S [66, 79]", countInRange(s, 66, 79), 1);
    checkInt("S [21, 49]", countInRange(s, 21, 49), 4);
    checkInt("S [60, 50] (low > high)", countInRange(s, 60, 50), 0);
    checkInt("empty tree", countInRange(NULL, 0, 100), 0);
    destroyTree(s);
}

// ---------------- Question 9 ----------------
static void del(const string& name, const int keys[], int n, int key, const string& expected) {
    TreeNode *t = bst(keys, n);
    start(name);
    t = deleteNode(t, key);
    string got = levelString(t);
    finish(got == expected, got, expected);
    destroyTree(t);
}

static void testQ9() {
    del("S delete 20 (leaf)", S_, N(S_), 20, "50 30 70 # 40 60 80 35 45 # 65");
    del("S delete 60 (only a right child)", S_, N(S_), 60, "50 30 70 20 40 65 80 # # 35 45");
    del("S delete 30 (two children)", S_, N(S_), 30, "50 35 70 20 40 60 80 # # # 45 # 65");
    del("S delete 50 (the root)", S_, N(S_), 50, "60 30 70 20 40 65 80 # # 35 45");
    del("S delete 99 (not in the tree)", S_, N(S_), 99, "50 30 70 20 40 60 80 # # 35 45 # 65");
    del("slides delete 70 (leaf)", SLIDE_, N(SLIDE_), 70, "50 40 60 30 45 # # # # 42");
    del("slides delete 45 (only a left child)", SLIDE_, N(SLIDE_), 45, "50 40 60 30 42 # 70");
    del("slides delete 40 (two children)", SLIDE_, N(SLIDE_), 40, "50 42 60 30 45 # 70");
    int one[] = { 8 };
    del("delete the only node", one, 1, 8, "(empty)");
    int rootLeft[] = { 8, 4, 2 };
    del("delete a root with only a left child", rootLeft, 3, 8, "4 2");
    start("delete from an empty tree");
    finish(deleteNode(NULL, 5) == NULL, "not NULL", "NULL");

    // Delete everything, one by one: the tree stays a BST.
    TreeNode *t = BST(S_);
    bool ok = true;
    start("S delete all values in insert order");
    for (int i = 0; i < N(S_) && ok; i++) {
        t = deleteNode(t, S_[i]);
        ok = isBST(t) && countNodes(t) == N(S_) - i - 1 && !search(t, S_[i]);
    }
    finish(ok && t == NULL);
    destroyTree(t);
}

// ---------------- Question 10 ----------------
static void testQ10() {
    int chain[] = { 1, 2, 3 };
    int notBst[] = { 1, 2, 3 };
    int inner[] = { 50, 30, 80, 20, 60, 90, 10, 55 };   // root balanced, 30 not
    int perfect[] = { 4, 2, 6, 1, 3, 5, 7 };
    int lean[] = { 5, 3, 8, 2, 4, 7, 10, 1, 6, 9, 11 };
    int bad[] = { 50, 30, 70, 20, 60, 55, 80 };          // 60 is right of 30 but left of 50
    TreeNode *s = BST(S_), *c = BST(chain), *nb = LV(notBst), *in = BST(inner);
    TreeNode *p = BST(perfect), *le = BST(lean), *b = LV(bad), *one = newTreeNode(1);
    checkBool("S", isAVL(s), true);
    checkBool("BST 1 2 3 inserted in order (a chain)", isAVL(c), false);
    checkBool("1 2 3 (balanced, but not a BST)", isAVL(nb), false);
    checkBool("root balanced, 30 is not", isAVL(in), false);
    checkBool("perfect BST", isAVL(p), true);
    checkBool("BST 5 3 8 2 4 7 10 1 6 9 11", isAVL(le), true);
    checkBool("50 30 70 20 60 55 80 (not a BST)", isAVL(b), false);
    checkBool("one node", isAVL(one), true);
    checkBool("empty tree", isAVL(NULL), true);
    TreeNode *t[] = { s, c, nb, in, p, le, b, one };
    for (int i = 0; i < N(t); i++) destroyTree(t[i]);
}

// ---------------- Question 11 ----------------
static void rot(const string& name, const int keys[], int n, bool right, const string& expected) {
    TreeNode *t = bst(keys, n);
    string before = inorderString(t);
    start(name);
    t = right ? rotateRight(t) : rotateLeft(t);
    string got = levelString(t);
    finish(got == expected, got, expected);
    checkStr(name + ": inorder unchanged", inorderString(t), before);
    destroyTree(t);
}

static void testQ11() {
    int ll[] = { 30, 20, 10 }, rr[] = { 10, 20, 30 };
    int big[] = { 50, 30, 70, 20, 40, 10 };
    int bigR[] = { 20, 10, 40, 30, 50, 60 };
    rot("rotateRight 30 20 10", ll, 3, true, "20 10 30");
    rot("rotateLeft 10 20 30", rr, 3, false, "20 10 30");
    rot("rotateRight 50 (40 moves under 50)", big, N(big), true, "30 20 50 10 # 40 70");
    rot("rotateLeft 20 (30 moves under 20)", bigR, N(bigR), false, "40 20 50 10 30 # 60");
    rot("rotateRight with no left child", rr, 3, true, "10 # 20 # 30");
    rot("rotateLeft with no right child", ll, 3, false, "30 20 # 10");
    start("rotateRight(NULL) and rotateLeft(NULL)");
    finish(rotateRight(NULL) == NULL && rotateLeft(NULL) == NULL, "not NULL", "NULL");
}

// ---------------- Question 12 ----------------
static bool allBalanced(TreeNode *p) {
    if (p == NULL) return true;
    int d = height(p->leftChildPtr) - height(p->rightChildPtr);
    return d >= -1 && d <= 1 && allBalanced(p->leftChildPtr) && allBalanced(p->rightChildPtr);
}

static void avl(const string& name, const int keys[], int n, const string& expected) {
    TreeNode *t = NULL;
    start(name);
    for (int i = 0; i < n; i++) t = avlInsert(t, keys[i]);
    string got = levelString(t);
    finish(got == expected, got, expected);
    destroyTree(t);
}

static void testQ12() {
    int ll[] = { 30, 20, 10 }, rr[] = { 10, 20, 30 }, lr[] = { 30, 10, 20 }, rl[] = { 10, 30, 20 };
    int seven[] = { 1, 2, 3, 4, 5, 6, 7 };
    int deep[] = { 50, 30, 70, 20, 10 };
    int weiss[] = { 3, 2, 1, 4, 5, 6, 7, 16, 15, 14, 13, 12, 11, 10, 8, 9 };
    avl("30 20 10 (left-left: single right rotation)", ll, 3, "20 10 30");
    avl("10 20 30 (right-right: single left rotation)", rr, 3, "20 10 30");
    avl("30 10 20 (left-right: double rotation)", lr, 3, "20 10 30");
    avl("10 30 20 (right-left: double rotation)", rl, 3, "20 10 30");
    avl("50 30 70 20 10 (rotation below the root)", deep, N(deep), "50 20 70 10 30");
    avl("1 2 3 4 5 6 7 (sorted input)", seven, N(seven), "4 2 6 1 3 5 7");
    avl("3 2 1 4 5 6 7 16 15 14 13 12 11 10 8 9", weiss, N(weiss),
        "7 4 13 2 6 11 15 1 3 5 # 9 12 14 16 # # # # # # 8 10");
    int dup[] = { 5, 5, 5 };
    avl("5 5 5 (a value is added only once)", dup, 3, "5");

    // 300 pseudo-random values: after every insert the tree must be an AVL tree.
    TreeNode *t = NULL;
    start("300 random inserts stay balanced");
    unsigned seed = 211;
    bool ok = true;
    int inserted = 0;
    for (int i = 0; i < 300 && ok; i++) {
        seed = seed * 1103515245u + 12345u;
        int x = (int)((seed >> 8) % 1000);
        if (!search(t, x)) inserted++;
        t = avlInsert(t, x);
        ok = isBST(t) && countNodes(t) == inserted && height(t) <= 12;
        ok = ok && allBalanced(t);   // checked without your isAVL
    }
    finish(ok);
    destroyTree(t);
}

typedef void (*TestFn)();

int main(int argc, char *argv[]) {
    const char *titles[] = { "",
        "countAtLevel", "maxWidth", "isComplete", "isSameTree", "isSymmetric", "countOneChild",
        "kthSmallest", "countInRange", "deleteNode", "isAVL", "rotateRight / rotateLeft", "avlInsert" };
    TestFn tests[] = { NULL, testQ1, testQ2, testQ3, testQ4, testQ5, testQ6,
                       testQ7, testQ8, testQ9, testQ10, testQ11, testQ12 };

    int only = 0;
    if (argc > 1 && string(argv[1]) != "all") {
        only = atoi(argv[1]);
        if (only < 1 || only > 12) {
            cout << "Usage: make test Q=1 ... Q=12 (or Q=all)\n";
            return 1;
        }
    }

    int questionsOk = 0, questionsRun = 0;
    for (int q = 1; q <= 12; q++) {
        if (only != 0 && q != only) continue;
        cout << "\nQuestion " << q << ": " << titles[q] << endl;
        qPassed = qTotal = 0;
        tests[q]();
        questionsRun++;
        if (qPassed == qTotal) questionsOk++;
        cout << "  -> " << qPassed << "/" << qTotal << "\n";
    }
    cout << "\n" << passed << "/" << total << " tests passed, "
         << questionsOk << "/" << questionsRun << " questions complete.\n";
    return passed == total ? 0 : 1;
}
