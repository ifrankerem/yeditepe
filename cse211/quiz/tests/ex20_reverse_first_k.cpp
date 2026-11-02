#include "tq_helpers.h"
#include "ts_helpers.h"
#include "../rendu/ex20_reverse_first_k.cpp"

static void expect(std::initializer_list<int> frontFirst, int k, const std::string& after) {
    Queue<int> q;
    t_tqfill(q, frontFirst);
    std::string what = "reverseFirstK(" + t_tqueue(q) + ", " + std::to_string(k) + ")";
    reverseFirstK(q, k);
    t_eq(t_tqueue(q), after, what);
}

int main() {
    expect({1, 2, 3, 4, 5}, 3, "[3 2 1 4 5]");
    expect({1, 2, 3, 4, 5}, 2, "[2 1 3 4 5]");
    expect({1, 2, 3, 4, 5}, 4, "[4 3 2 1 5]");
    expect({1, 2, 3, 4, 5}, 5, "[5 4 3 2 1]");
    expect({1, 2, 3, 4, 5}, 9, "[5 4 3 2 1]");
    expect({1, 2, 3}, 1, "[1 2 3]");
    expect({1, 2, 3}, 0, "[1 2 3]");
    expect({1, 2, 3}, -1, "[1 2 3]");
    expect({}, 2, "[]");
    expect({6, 6, 7}, 2, "[6 6 7]");

    Queue<char> c;
    t_tqfill(c, {'a', 'b', 'c', 'd'});
    reverseFirstK(c, 3);
    t_eq(t_tqueue(c), std::string("[c b a d]"), "reverseFirstK(Queue<char> [a b c d], 3)");
    return t_result("ex20_reverse_first_k");
}
