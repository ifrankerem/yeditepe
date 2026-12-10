#include "tr_helpers.h"
#include "../rendu/ex45_kth_smallest.cpp"

int main() {
    TreeNode *s = t_S();   // inorder: 20 30 35 40 45 50 60 65 70 80
    int expected[] = {20, 30, 35, 40, 45, 50, 60, 65, 70, 80};
    for (int k = 1; k <= 10; k++)
        t_eq(kthSmallest(s, k), expected[k - 1], "kthSmallest(S, " + std::to_string(k) + ")");
    t_eq(kthSmallest(s, 11), -1, "kthSmallest(S, 11): k too big");
    t_eq(kthSmallest(s, 0), -1, "kthSmallest(S, 0)");
    t_eq(kthSmallest(s, -2), -1, "kthSmallest(S, -2)");
    t_eq(kthSmallest(NULL, 1), -1, "kthSmallest(empty, 1)");
    t_eq(t_level(s), std::string("50 30 70 20 40 60 80 # # 35 45 # 65"), "S is unchanged");
    destroyTree(s);
    TreeNode *chain = t_bst({5, 4, 3, 2, 1});
    t_eq(kthSmallest(chain, 2), 2, "kthSmallest(BST 5 4 3 2 1, 2)");
    destroyTree(chain);
    return t_result("ex45_kth_smallest");
}
