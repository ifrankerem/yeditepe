#include "tr_helpers.h"
#include "../rendu/ex39_count_at_level.cpp"

int main() {
    TreeNode *a = t_A(), *s = t_S(), *chain = t_tree({1, 2, t_NIL, 3, t_NIL, 4});
    t_eq(countAtLevel(a, 1), 1, "A, level 1");
    t_eq(countAtLevel(a, 2), 2, "A, level 2");
    t_eq(countAtLevel(a, 3), 3, "A, level 3");
    t_eq(countAtLevel(a, 4), 0, "A, level 4 (below the leaves)");
    t_eq(countAtLevel(a, 0), 0, "A, level 0 (no such level)");
    t_eq(countAtLevel(a, -3), 0, "A, level -3");
    t_eq(countAtLevel(s, 3), 4, "S, level 3");
    t_eq(countAtLevel(s, 4), 3, "S, level 4");
    t_eq(countAtLevel(chain, 4), 1, "chain 1-2-3-4, level 4");
    t_eq(countAtLevel(NULL, 1), 0, "empty tree, level 1");
    t_eq(t_level(a), std::string("1 2 3 4 5 # 6"), "A is unchanged");
    destroyTree(a); destroyTree(s); destroyTree(chain);
    return t_result("ex39_count_at_level");
}
