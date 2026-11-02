#include "tq_helpers.h"
#include "../rendu/ex36_queue_union.cpp"

static void expect(std::initializer_list<char> qa, std::initializer_list<char> qb, const std::string& result) {
    Queue<char> a, b;
    t_tqfill(a, qa);
    t_tqfill(b, qb);
    std::string what = "uniqueUnion(" + t_tqueue(a) + ", " + t_tqueue(b) + ")";
    Queue<char> r = uniqueUnion(a, b);
    t_eq(t_tqueue(r), result, what);
    r.enqueue('!');                    // the result must still work as a queue
    t_eq(t_tqueue(r), result.substr(0, result.size() - 1) + (result == "[]" ? "!]" : " !]"),
         what + ", then enqueue('!')");
}

int main() {
    expect({'a', 'b', 'c'}, {'b', 'c', 'd'}, "[a b c d]");
    expect({'a', 'a', 'b'}, {'b', 'c'}, "[a b c]");
    expect({}, {'x', 'y', 'x'}, "[x y]");
    expect({'k'}, {}, "[k]");
    expect({}, {}, "[]");
    expect({'z', 'y', 'z'}, {'y', 'x', 'z'}, "[z y x]");
    expect({'a', 'b'}, {'a', 'b'}, "[a b]");
    expect({'q', 'q', 'q'}, {'q'}, "[q]");
    return t_result("ex36_queue_union");
}
