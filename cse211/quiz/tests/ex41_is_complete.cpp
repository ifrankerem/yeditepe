#include "tr_helpers.h"
#include "../rendu/ex41_is_complete.cpp"

static void expect(TreeNode *t, bool expected, const std::string& name) {
    t_eq(isComplete(t), expected, "isComplete(" + name + ")");
    destroyTree(t);
}

int main() {
    expect(t_tree({1, 2, 3, 4, 5, 6, 7}), true, "1 2 3 4 5 6 7, full");
    expect(t_tree({1, 2, 3, 4, 5, 6}), true, "1 2 3 4 5 6");
    expect(t_tree({1, 2, 3, 4}), true, "1 2 3 4");
    expect(t_tree({1, 2}), true, "1 2");
    expect(t_tree({1}), true, "one node");
    expect(NULL, true, "empty tree");
    expect(t_A(), false, "A = 1 2 3 4 5 # 6, gap before 6");
    expect(t_tree({1, 2, 3, t_NIL, 4}), false, "1 2 3 # 4, right child alone");
    expect(t_tree({1, t_NIL, 2}), false, "1 # 2");
    expect(t_tree({1, 2, 3, 4, t_NIL, 5}), false, "1 2 3 4 # 5");
    expect(t_tree({1, 2, t_NIL, 3}), false, "1 2 # 3");
    expect(t_tree({1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}), true, "1 .. 12");
    expect(t_tree({1, 2, 3, 4, 5, 6, 7, t_NIL, t_NIL, t_NIL, t_NIL, 8}), false, "1 .. 7 # # # # 8");
    return t_result("ex41_is_complete");
}
