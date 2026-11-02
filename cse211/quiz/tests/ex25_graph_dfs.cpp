#include "g_helpers.h"
#include "../rendu/ex25_graph_dfs.cpp"

static void expect(const Graph& g, const std::string& name, int start, const std::string& order) {
    t_eq(g.dfs(start), order, name + ".dfs(" + std::to_string(start) + ")");
}

int main() {
    expect(t_slide8(), "slide8", 0, "0 1 4 3 2");
    expect(t_slide8(), "slide8", 2, "2 0 1 4 3");
    expect(t_ladder(), "ladder", 0, "0 1 2 3 7 6 5 4");
    expect(t_ladder(), "ladder", 5, "5 1 0 4 2 3 7 6");
    expect(t_slide12(), "slide12 (directed)", 0, "0 1 4 3 2");
    expect(t_slide12(), "slide12 (directed)", 3, "3 2 0 1 4");
    expect(t_slide12(), "slide12 (directed)", 4, "4");
    Graph parts = t_graph(6, false, {{0, 1}, {2, 3}, {3, 4}});
    expect(parts, "two parts", 4, "4 3 2");
    expect(parts, "two parts", 5, "5");
    return t_result("ex25_graph_dfs");
}
