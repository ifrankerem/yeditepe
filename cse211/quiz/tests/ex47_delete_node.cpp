#include "tr_helpers.h"
#include "../rendu/ex47_delete_node.cpp"

static void expect(TreeNode *t, int key, const std::string& expected, const std::string& name) {
    t = deleteNode(t, key);
    t_eq(t_level(t), expected, name + " delete " + std::to_string(key));
    destroyTree(t);
}

int main() {
    expect(t_S(), 20, "50 30 70 # 40 60 80 35 45 # 65", "S (leaf)");
    expect(t_S(), 60, "50 30 70 20 40 65 80 # # 35 45", "S (only a right child)");
    expect(t_S(), 30, "50 35 70 20 40 60 80 # # # 45 # 65", "S (two children)");
    expect(t_S(), 50, "60 30 70 20 40 65 80 # # 35 45", "S (the root)");
    expect(t_S(), 99, "50 30 70 20 40 60 80 # # 35 45 # 65", "S (not in the tree)");
    expect(t_bst({50, 40, 60, 30, 45, 70, 42}), 70, "50 40 60 30 45 # # # # 42", "slides (leaf)");
    expect(t_bst({50, 40, 60, 30, 45, 70, 42}), 45, "50 40 60 30 42 # 70", "slides (only a left child)");
    expect(t_bst({50, 40, 60, 30, 45, 70, 42}), 40, "50 42 60 30 45 # 70", "slides (two children)");
    expect(t_bst({8}), 8, "(empty)", "one node");
    expect(t_bst({8, 4, 2}), 8, "4 2", "root with only a left child");
    t_check(deleteNode(NULL, 5) == NULL, "deleteNode(empty, 5) must return NULL");

    TreeNode *t = t_S();
    int keys[] = {50, 30, 70, 20, 40, 60, 80, 35, 45, 65};
    for (int i = 0; i < 10; i++) {
        t = deleteNode(t, keys[i]);
        t_check(isBST(t) && countNodes(t) == 9 - i && !search(t, keys[i]),
                "S, delete everything in insert order: wrong after deleting " + std::to_string(keys[i]));
    }
    t_check(t == NULL, "S, delete everything: the tree must be empty (NULL) at the end");
    destroyTree(t);
    return t_result("ex47_delete_node");
}
