#include "tr_helpers.h"
#include "../rendu/ex44_one_child.cpp"

static void expect(TreeNode *t, int expected, const std::string& name) {
    t_eq(countOneChild(t), expected, "countOneChild(" + name + ")");
    destroyTree(t);
}

int main() {
    expect(t_A(), 1, "A: only 3");
    expect(t_S(), 1, "S: only 60");
    expect(t_tree({1, 2, 3, 4, 5, 6, 7}), 0, "full tree");
    expect(t_tree({1, 2, t_NIL, 3, t_NIL, 4}), 3, "chain 1-2-3-4");
    expect(t_tree({1, t_NIL, 2, 3}), 2, "1 # 2 3");
    expect(t_tree({1}), 0, "one node");
    expect(NULL, 0, "empty tree");
    return t_result("ex44_one_child");
}
