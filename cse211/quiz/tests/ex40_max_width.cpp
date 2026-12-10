#include "tr_helpers.h"
#include "../rendu/ex40_max_width.cpp"

int main() {
    TreeNode *a = t_A(), *s = t_S(), *full = t_tree({1, 2, 3, 4, 5, 6, 7});
    TreeNode *chain = t_tree({1, 2, t_NIL, 3, t_NIL, 4}), *one = t_tree({7});
    TreeNode *mid = t_tree({1, 2, 3, 4, 5, 6, 7, 8});   // level 3 has 4, level 4 has 1
    t_eq(maxWidth(a), 3, "A");
    t_eq(maxWidth(s), 4, "S (the widest level is not the last one)");
    t_eq(maxWidth(full), 4, "full tree of height 3");
    t_eq(maxWidth(mid), 4, "1 2 3 4 5 6 7 8");
    t_eq(maxWidth(chain), 1, "chain");
    t_eq(maxWidth(one), 1, "one node");
    t_eq(maxWidth(NULL), 0, "empty tree");
    destroyTree(a); destroyTree(s); destroyTree(full); destroyTree(chain); destroyTree(one); destroyTree(mid);
    return t_result("ex40_max_width");
}
