#include "tr_helpers.h"
#include "../rendu/ex50_avl_insert.cpp"

static void expect(std::initializer_list<int> keys, const std::string& expected, const std::string& name) {
    TreeNode *t = NULL;
    for (int k : keys) t = avlInsert(t, k);
    t_eq(t_level(t), expected, "insert " + name);
    destroyTree(t);
}

static bool t_allBalanced(TreeNode *p) {
    if (p == NULL) return true;
    int d = height(p->leftChildPtr) - height(p->rightChildPtr);
    return d >= -1 && d <= 1 && t_allBalanced(p->leftChildPtr) && t_allBalanced(p->rightChildPtr);
}

int main() {
    expect({30, 20, 10}, "20 10 30", "30 20 10 (left-left)");
    expect({10, 20, 30}, "20 10 30", "10 20 30 (right-right)");
    expect({30, 10, 20}, "20 10 30", "30 10 20 (left-right)");
    expect({10, 30, 20}, "20 10 30", "10 30 20 (right-left)");
    expect({50, 30, 70, 20, 10}, "50 20 70 10 30", "50 30 70 20 10 (rotation below the root)");
    expect({1, 2, 3, 4, 5, 6, 7}, "4 2 6 1 3 5 7", "1 2 3 4 5 6 7");
    expect({3, 2, 1, 4, 5, 6, 7, 16, 15, 14, 13, 12, 11, 10, 8, 9},
           "7 4 13 2 6 11 15 1 3 5 # 9 12 14 16 # # # # # # 8 10", "3 2 1 4 5 6 7 16 15 14 13 12 11 10 8 9");
    expect({5, 5, 5}, "5", "5 5 5 (a value is added once)");

    TreeNode *t = NULL;
    unsigned seed = 211;
    int inserted = 0;
    bool ok = true;
    for (int i = 0; i < 300 && ok; i++) {
        seed = seed * 1103515245u + 12345u;
        int x = (int)((seed >> 8) % 1000);
        if (!search(t, x)) inserted++;
        t = avlInsert(t, x);
        ok = isBST(t) && countNodes(t) == inserted && t_allBalanced(t);
    }
    t_check(ok, "300 random inserts: after every insert the tree must be a balanced BST");
    destroyTree(t);
    return t_result("ex50_avl_insert");
}
