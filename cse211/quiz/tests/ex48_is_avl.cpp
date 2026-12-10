#include "tr_helpers.h"
#include "../rendu/ex48_is_avl.cpp"

static void expect(TreeNode *t, bool expected, const std::string& name) {
    t_eq(isAVL(t), expected, "isAVL(" + name + ")");
    destroyTree(t);
}

int main() {
    expect(t_S(), true, "S");
    expect(t_bst({1, 2, 3}), false, "BST 1 2 3 inserted in order, a chain");
    expect(t_tree({1, 2, 3}), false, "1 2 3 in level order: balanced, not a BST");
    expect(t_bst({50, 30, 80, 20, 60, 90, 10, 55}), false, "BST 50 30 80 20 60 90 10 55: root balanced, 30 not");
    expect(t_bst({4, 2, 6, 1, 3, 5, 7}), true, "perfect BST");
    expect(t_bst({5, 3, 8, 2, 4, 7, 10, 1, 6, 9, 11}), true, "BST 5 3 8 2 4 7 10 1 6 9 11");
    expect(t_tree({50, 30, 70, 20, 60, 55, 80}), false, "50 30 70 20 60 55 80: 60 is right of 30, left of 50");
    expect(t_bst({8, 4, 12, 2, 6, 10, 14, 1}), true, "one level deeper on the left");
    expect(t_bst({8, 4, 12, 2, 1}), false, "4 has height 2 on the left, 0 on the right");
    expect(t_tree({1}), true, "one node");
    expect(NULL, true, "empty tree");
    return t_result("ex48_is_avl");
}
