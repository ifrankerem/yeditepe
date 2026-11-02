#include "tq_helpers.h"
#include "../rendu/ex30_queue_palindrome.cpp"

static void expect(std::initializer_list<int> frontFirst, bool result) {
    Queue<int> q;
    t_tqfill(q, frontFirst);
    std::string before = t_tqueue(q);
    t_eq(q.isPalindrome(), result, before + ".isPalindrome()");
    t_eq(t_tqueue(q), before, before + ".isPalindrome() must leave the queue unchanged");
    q.enqueue(99);                     // the queue must still work after the call
    t_eq(t_tqueue(q), before.substr(0, before.size() - 1) + (before == "[]" ? "99]" : " 99]"),
         before + ".isPalindrome(), then enqueue(99)");
}

int main() {
    expect({1, 2, 3, 2, 1}, true);
    expect({1, 2, 2, 1}, true);
    expect({1, 2, 3}, false);
    expect({1, 2, 3, 1}, false);
    expect({1, 2, 1, 1}, false);
    expect({4, 4}, true);
    expect({4, 5}, false);
    expect({8}, true);
    expect({}, true);

    Queue<char> r;
    t_tqfill(r, {'r', 'a', 'd', 'a', 'r'});
    t_eq(r.isPalindrome(), true, "Queue<char> [r a d a r].isPalindrome()");
    Queue<char> h;
    t_tqfill(h, {'h', 'e', 'l', 'l', 'o'});
    t_eq(h.isPalindrome(), false, "Queue<char> [h e l l o].isPalindrome()");
    t_eq(t_tqueue(h), std::string("[h e l l o]"), "[h e l l o].isPalindrome() must leave the queue unchanged");
    return t_result("ex30_queue_palindrome");
}
