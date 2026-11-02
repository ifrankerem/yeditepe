#include "tq_helpers.h"
#include "../rendu/ex37_fill_gaps.cpp"

static void expect(std::initializer_list<int> frontFirst, const std::string& after) {
    Queue<int> q;
    t_tqfill(q, frontFirst);
    std::string what = "fillGaps(" + t_tqueue(q) + ")";
    fillGaps(q);
    t_eq(t_tqueue(q), after, what);
    q.enqueue(99);                     // the queue must still work after the call
    t_eq(t_tqueue(q), after.substr(0, after.size() - 1) + (after == "[]" ? "99]" : " 99]"),
         what + ", then enqueue(99)");
}

int main() {
    expect({1, 3, 5, 7, 11}, "[1 2 3 4 5 6 7 8 9 10 11]");
    expect({2, 6}, "[2 3 4 5 6]");
    expect({1, 2, 3}, "[1 2 3]");
    expect({4}, "[4]");
    expect({}, "[]");
    expect({-2, 1}, "[-2 -1 0 1]");
    expect({10, 11, 15}, "[10 11 12 13 14 15]");
    expect({0, 5, 6, 8}, "[0 1 2 3 4 5 6 7 8]");
    return t_result("ex37_fill_gaps");
}
