#include "tr_helpers.h"
#include "../rendu/ex42_same_tree.cpp"

static void expect(TreeNode *a, TreeNode *b, bool expected, const std::string& name) {
    t_eq(isSameTree(a, b), expected, "isSameTree(" + name + ")");
    destroyTree(a); destroyTree(b);
}

int main() {
    expect(t_A(), t_A(), true, "A, a copy of A");
    expect(t_A(), t_tree({1, 2, 3, 4, 5, 6}), false, "A, 1 2 3 4 5 6: 6 is on the other side");
    expect(t_tree({1, 2, 3}), t_tree({1, 2, 4}), false, "1 2 3, 1 2 4");
    expect(t_tree({1, 2}), t_tree({1, t_NIL, 2}), false, "1 2, 1 # 2");
    expect(t_tree({1, 2, 3}), t_tree({1, 2, 3, 4}), false, "1 2 3, 1 2 3 4");
    expect(t_tree({1, 2, 3, 4}), t_tree({1, 2, 3}), false, "1 2 3 4, 1 2 3");
    expect(NULL, NULL, true, "empty, empty");
    expect(NULL, t_tree({1}), false, "empty, one node");
    expect(t_tree({1}), NULL, false, "one node, empty");
    TreeNode *s = t_S();
    t_eq(isSameTree(s, s), true, "isSameTree(S, S)");
    destroyTree(s);
    return t_result("ex42_same_tree");
}
