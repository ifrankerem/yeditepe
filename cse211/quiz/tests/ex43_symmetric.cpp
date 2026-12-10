#include "tr_helpers.h"
#include "../rendu/ex43_symmetric.cpp"

static void expect(TreeNode *t, bool expected, const std::string& name) {
    t_eq(isSymmetric(t), expected, "isSymmetric(" + name + ")");
    destroyTree(t);
}

int main() {
    expect(t_tree({1, 2, 2, 3, 4, 4, 3}), true, "1 2 2 3 4 4 3");
    expect(t_tree({1, 2, 2, 3, t_NIL, t_NIL, 3}), true, "1 2 2 3 # # 3");
    expect(t_tree({1, 2, 2, t_NIL, 3, t_NIL, 3}), false, "1 2 2 # 3 # 3");
    expect(t_tree({1, 2, 2, 3, 4, 3, 4}), false, "1 2 2 3 4 3 4, values not mirrored");
    expect(t_tree({1, 2, 2, 3, 4, 5, 3}), false, "1 2 2 3 4 5 3, outside pair ok, inside 4 vs 5");
    expect(t_tree({1, 2, 2, 3, 4, 4, 5}), false, "1 2 2 3 4 4 5, inside pair ok, outside 3 vs 5");
    expect(t_tree({1, 2, 3}), false, "1 2 3");
    expect(t_tree({1, 2}), false, "1 2");
    expect(t_tree({5}), true, "one node");
    expect(NULL, true, "empty tree");
    expect(t_tree({1, 2, 2, 3, 4, 4, 3, 5, t_NIL, t_NIL, 6, 6, t_NIL, t_NIL, 5}), true, "4 levels");
    expect(t_tree({1, 2, 2, 3, 4, 4, 3, 5, t_NIL, t_NIL, 6, 6, t_NIL, 5}), false, "4 levels, 5 on the wrong side");
    return t_result("ex43_symmetric");
}
