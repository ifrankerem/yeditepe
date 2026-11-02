#include "tq_helpers.h"
#include "../rendu/ex28_queue_insert_sorted.cpp"

// Has only <, so a solution that uses >, <=, >= or == does not compile.
struct t_OnlyLess {
    int v;
    bool operator<(const t_OnlyLess& o) const { return v < o.v; }
};

static void expect(std::initializer_list<int> frontFirst, int x, const std::string& after) {
    Queue<int> q;
    t_tqfill(q, frontFirst);
    std::string what = t_tqueue(q) + ".insertSorted(" + std::to_string(x) + ")";
    q.insertSorted(x);
    t_eq(t_tqueue(q), after, what);
}

int main() {
    expect({1, 3, 5, 7}, 4, "[1 3 4 5 7]");
    expect({1, 3, 5, 7}, 0, "[0 1 3 5 7]");
    expect({1, 3, 5, 7}, 9, "[1 3 5 7 9]");
    expect({1, 3, 5, 7}, 1, "[1 1 3 5 7]");
    expect({1, 3, 5, 7}, 7, "[1 3 5 7 7]");
    expect({2, 2, 3}, 2, "[2 2 2 3]");
    expect({5}, 3, "[3 5]");
    expect({5}, 8, "[5 8]");
    expect({}, 4, "[4]");

    Queue<int> q;                      // build a queue only by insertSorted
    for (int v : {5, 1, 4, 2, 3, 0, 6}) q.insertSorted(v);
    t_eq(t_tqueue(q), std::string("[0 1 2 3 4 5 6]"), "insertSorted 5 1 4 2 3 0 6 into []");

    Queue<char> c;
    t_tqfill(c, {'a', 'c', 'e'});
    c.insertSorted('d');
    t_eq(t_tqueue(c), std::string("[a c d e]"), "Queue<char> [a c e].insertSorted('d')");

    Queue<t_OnlyLess> o;
    for (int v : {1, 4, 6}) o.enqueue(t_OnlyLess{v});
    o.insertSorted(t_OnlyLess{5});
    std::string got;
    t_OnlyLess item{0};
    while (o.dequeue(item)) got += std::to_string(item.v) + " ";
    t_eq(got, std::string("1 4 5 6 "), "type with only < : [1 4 6].insertSorted(5)");
    return t_result("ex28_queue_insert_sorted");
}
