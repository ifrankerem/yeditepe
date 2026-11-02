#include "tq_helpers.h"
#include "../rendu/ex35_senate.cpp"

static void expect(const std::string& senate, const std::string& result) {
    t_eq(predictVictory(senate), result, "predictVictory(\"" + senate + "\")");
}

int main() {
    expect("RD", "Radiant");
    expect("RDD", "Dire");
    expect("R", "Radiant");
    expect("DDRRR", "Dire");
    expect("RRDDD", "Radiant");
    expect("DRDRR", "Dire");
    expect("DRRDRDRDRDDRDRDR", "Radiant");
    return t_result("ex35_senate");
}
