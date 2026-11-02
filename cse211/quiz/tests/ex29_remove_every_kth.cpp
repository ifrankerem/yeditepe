#include "tq_helpers.h"
#include "../rendu/ex29_remove_every_kth.cpp"

static void expect(std::initializer_list<int> frontFirst, int k, int removed, const std::string& after) {
    Queue<int> q;
    t_tqfill(q, frontFirst);
    std::string what = "removeEveryKth(" + t_tqueue(q) + ", " + std::to_string(k) + ")";
    t_eq(removeEveryKth(q, k), removed, what + " return value");
    t_eq(t_tqueue(q), after, what);
}

int main() {
    expect({1, 2, 3, 4, 5, 6, 7}, 3, 2, "[1 2 4 5 7]");
    expect({1, 2, 3, 4, 5, 6}, 2, 3, "[1 3 5]");
    expect({1, 2, 3, 4, 5, 6}, 3, 2, "[1 2 4 5]");
    expect({1, 2, 3, 4, 5}, 5, 1, "[1 2 3 4]");
    expect({1, 2, 3}, 1, 3, "[]");
    expect({1, 2, 3}, 3, 1, "[1 2]");
    expect({1, 2, 3}, 5, 0, "[1 2 3]");
    expect({1, 2, 3}, 0, 0, "[1 2 3]");
    expect({1, 2, 3}, -2, 0, "[1 2 3]");
    expect({7, 7, 7, 7}, 2, 2, "[7 7]");
    expect({}, 2, 0, "[]");

    Queue<char> c;
    t_tqfill(c, {'a', 'b', 'c', 'd'});
    t_eq(removeEveryKth(c, 2), 2, "removeEveryKth(Queue<char> [a b c d], 2) return value");
    t_eq(t_tqueue(c), std::string("[a c]"), "removeEveryKth(Queue<char> [a b c d], 2)");
    return t_result("ex29_remove_every_kth");
}
