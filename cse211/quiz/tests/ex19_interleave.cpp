#include "tq_helpers.h"
#include "../rendu/ex19_interleave.cpp"

static void expect(std::initializer_list<int> frontFirst, const std::string& after) {
    Queue<int> q;
    t_tqfill(q, frontFirst);
    std::string what = "interleave(" + t_tqueue(q) + ")";
    interleave(q);
    t_eq(t_tqueue(q), after, what);
}

int main() {
    expect({1, 2, 3, 4, 5, 6}, "[1 4 2 5 3 6]");
    expect({1, 2, 3, 4, 5}, "[1 4 2 5 3]");
    expect({1, 2, 3, 4}, "[1 3 2 4]");
    expect({7, 8}, "[7 8]");
    expect({7, 8, 9}, "[7 9 8]");
    expect({7}, "[7]");
    expect({}, "[]");
    expect({5, 5, 1, 1}, "[5 1 5 1]");

    Queue<char> c;
    t_tqfill(c, {'a', 'b', 'c', 'x', 'y', 'z'});
    interleave(c);
    t_eq(t_tqueue(c), std::string("[a x b y c z]"), "interleave(Queue<char> [a b c x y z])");
    return t_result("ex19_interleave");
}
