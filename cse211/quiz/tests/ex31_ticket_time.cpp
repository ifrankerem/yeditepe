#include "tq_helpers.h"
#include "../rendu/ex31_ticket_time.cpp"

static void expect(std::initializer_list<int> list, int k, int result) {
    int t[16], n = 0;
    std::string shown;
    for (int v : list) { t[n++] = v; shown += (shown.empty() ? "" : " ") + std::to_string(v); }
    std::string what = "timeToBuy({" + shown + "}, k " + std::to_string(k) + ")";
    t_eq(timeToBuy(t, n, k), result, what);
    int i = 0;
    bool same = true;
    for (int v : list) same = same && t[i++] == v;
    t_eq(same, true, what + " must not change tickets[]");
}

int main() {
    expect({2, 3, 2}, 2, 6);
    expect({5, 1, 1, 1}, 0, 8);
    expect({1, 1, 1}, 1, 2);
    expect({7}, 0, 7);
    expect({3, 1, 4, 1, 5}, 4, 14);
    expect({3, 1, 4, 1, 5}, 2, 12);
    expect({2, 2, 2, 2}, 0, 5);
    return t_result("ex31_ticket_time");
}
