#include "tr_helpers.h"
#include "../rendu/ex46_count_in_range.cpp"

static void expect(TreeNode *s, int low, int high, int expected) {
    t_eq(countInRange(s, low, high), expected,
         "countInRange(S, " + std::to_string(low) + ", " + std::to_string(high) + ")");
}

int main() {
    TreeNode *s = t_S();
    expect(s, 35, 65, 6);
    expect(s, 0, 100, 10);
    expect(s, 51, 59, 0);
    expect(s, 80, 80, 1);
    expect(s, 66, 79, 1);
    expect(s, 21, 49, 4);
    expect(s, 50, 50, 1);
    expect(s, 60, 50, 0);
    expect(s, 81, 1000, 0);
    t_eq(countInRange(NULL, 0, 100), 0, "countInRange(empty, 0, 100)");
    t_eq(t_level(s), std::string("50 30 70 20 40 60 80 # # 35 45 # 65"), "S is unchanged");
    destroyTree(s);
    return t_result("ex46_count_in_range");
}
