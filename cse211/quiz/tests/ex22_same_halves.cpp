#include "tq_helpers.h"
#include "../rendu/ex22_same_halves.cpp"

static void expect(const std::string& str, bool result) {
    t_eq(inLanguage(str), result, "inLanguage(\"" + str + "\")");
}

int main() {
    expect("abc$abc", true);
    expect("abc$cba", false);
    expect("$", true);
    expect("a$a", true);
    expect("aab$aab", true);
    expect("ab$abc", false);
    expect("abc$ab", false);
    expect("ab$ba", false);
    expect("ab$a$b", false);
    expect("$$", false);
    expect("abc", false);
    expect("", false);
    expect("a$", false);
    expect("$a", false);
    return t_result("ex22_same_halves");
}
