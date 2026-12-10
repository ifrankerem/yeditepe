#include "tr_helpers.h"
#include "../rendu/ex49_rotate.cpp"

static void expect(TreeNode *t, bool right, const std::string& expected, const std::string& name) {
    std::string before = t_inorder(t);
    t = right ? rotateRight(t) : rotateLeft(t);
    std::string call = std::string(right ? "rotateRight(" : "rotateLeft(") + name + ")";
    t_eq(t_level(t), expected, call);
    t_eq(t_inorder(t), before, call + ": the inorder must not change");
    destroyTree(t);
}

int main() {
    expect(t_bst({30, 20, 10}), true, "20 10 30", "30 20 10");
    expect(t_bst({10, 20, 30}), false, "20 10 30", "10 20 30");
    expect(t_bst({50, 30, 70, 20, 40, 10}), true, "30 20 50 10 # 40 70", "BST 50 30 70 20 40 10");
    expect(t_bst({20, 10, 40, 30, 50, 60}), false, "40 20 50 10 30 # 60", "BST 20 10 40 30 50 60");
    expect(t_bst({10, 20, 30}), true, "10 # 20 # 30", "10 20 30, no left child");
    expect(t_bst({30, 20, 10}), false, "30 20 # 10", "30 20 10, no right child");
    t_check(rotateRight(NULL) == NULL, "rotateRight(NULL) must return NULL");
    t_check(rotateLeft(NULL) == NULL, "rotateLeft(NULL) must return NULL");
    return t_result("ex49_rotate");
}
