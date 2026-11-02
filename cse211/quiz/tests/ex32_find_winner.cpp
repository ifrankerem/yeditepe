#include "tq_helpers.h"
#include "../rendu/ex32_find_winner.cpp"

static void expect(int n, int k, int result) {
    t_eq(findWinner(n, k), result, "findWinner(" + std::to_string(n) + ", " + std::to_string(k) + ")");
}

int main() {
    expect(5, 2, 3);
    expect(6, 5, 1);
    expect(1, 3, 1);
    expect(7, 1, 7);
    expect(4, 6, 3);
    expect(10, 3, 4);
    return t_result("ex32_find_winner");
}
