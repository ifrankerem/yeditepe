#include "tq_helpers.h"
#include "../rendu/ex34_binary_numbers.cpp"

static void expect(int n, const std::string& result) {
    t_eq(binaryNumbers(n), result, "binaryNumbers(" + std::to_string(n) + ")");
}

int main() {
    expect(5, "1 10 11 100 101");
    expect(1, "1");
    expect(0, "");
    expect(8, "1 10 11 100 101 110 111 1000");
    expect(-3, "");
    return t_result("ex34_binary_numbers");
}
