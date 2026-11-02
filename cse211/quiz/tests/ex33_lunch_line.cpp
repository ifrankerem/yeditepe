#include "tq_helpers.h"
#include "../rendu/ex33_lunch_line.cpp"

static std::string t_join(std::initializer_list<int> list) {
    std::string out;
    for (int v : list) out += (out.empty() ? "" : " ") + std::to_string(v);
    return "{" + out + "}";
}

static void expect(std::initializer_list<int> st, std::initializer_list<int> sw, int result) {
    int a[16], b[16], n = 0, m = 0;
    for (int v : st) a[n++] = v;
    for (int v : sw) b[m++] = v;
    t_eq(countHungry(a, b, n), result, "countHungry(" + t_join(st) + ", " + t_join(sw) + ")");
}

int main() {
    expect({1, 1, 0, 0}, {0, 1, 0, 1}, 0);
    expect({1, 1, 1, 0, 0, 1}, {1, 0, 0, 0, 1, 1}, 3);
    expect({0, 0, 0}, {1, 0, 0}, 3);
    expect({1}, {1}, 0);
    expect({0, 1}, {1, 1}, 1);
    expect({}, {}, 0);
    return t_result("ex33_lunch_line");
}
