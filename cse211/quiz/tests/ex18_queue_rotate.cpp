#include "tq_helpers.h"
#include "../rendu/ex18_queue_rotate.cpp"

static void expect(std::initializer_list<int> frontFirst, int k,
                   const std::string& after, const std::string& afterEnqueue) {
    Queue<int> q;
    t_tqfill(q, frontFirst);
    std::string what = t_tqueue(q) + ".rotate(" + std::to_string(k) + ")";
    q.rotate(k);
    t_eq(t_tqueue(q), after, what);
    q.enqueue(99);                     // catches a wrong backPtr or a cycle
    t_eq(t_tqueue(q), afterEnqueue, what + ", then enqueue(99)");
    int x = 0;
    while (q.dequeue(x)) {}
    q.enqueue(1);                      // catches a stale frontPtr
    t_eq(t_tqueue(q), std::string("[1]"), what + ", then empty it and enqueue(1)");
}

int main() {
    expect({1, 2, 3, 4, 5}, 2, "[3 4 5 1 2]", "[3 4 5 1 2 99]");
    expect({1, 2, 3, 4, 5}, 1, "[2 3 4 5 1]", "[2 3 4 5 1 99]");
    expect({1, 2, 3, 4, 5}, 4, "[5 1 2 3 4]", "[5 1 2 3 4 99]");
    expect({1, 2, 3, 4, 5}, 5, "[1 2 3 4 5]", "[1 2 3 4 5 99]");
    expect({1, 2, 3}, 7, "[2 3 1]", "[2 3 1 99]");
    expect({1, 2, 3, 4, 5}, 8, "[4 5 1 2 3]", "[4 5 1 2 3 99]");      // 8 % 5 = 3
    expect({1, 2, 3, 4, 5}, 12, "[3 4 5 1 2]", "[3 4 5 1 2 99]");     // 12 % 5 = 2
    expect({1, 2, 3}, 6, "[1 2 3]", "[1 2 3 99]");                    // 6 % 3 = 0
    expect({1, 2, 3}, 0, "[1 2 3]", "[1 2 3 99]");
    expect({1, 2, 3}, -2, "[1 2 3]", "[1 2 3 99]");
    expect({8}, 3, "[8]", "[8 99]");
    expect({4, 6}, 1, "[6 4]", "[6 4 99]");
    expect({}, 3, "[]", "[99]");

    Queue<char> c;                     // must be a template, not only int
    t_tqfill(c, {'a', 'b', 'c'});
    c.rotate(1);
    t_eq(t_tqueue(c), std::string("[b c a]"), "Queue<char> [a b c].rotate(1)");
    return t_result("ex18_queue_rotate");
}
