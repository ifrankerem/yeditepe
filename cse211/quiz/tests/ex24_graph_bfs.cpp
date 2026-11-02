#include "g_helpers.h"
#include "../rendu/ex24_graph_bfs.cpp"

static void expect(const Graph& g, const std::string& name, int start, const std::string& order) {
    t_eq(g.bfs(start), order, name + ".bfs(" + std::to_string(start) + ")");
}

int main() {
    expect(t_slide8(), "slide8", 0, "0 1 2 3 4");
    expect(t_slide8(), "slide8", 4, "4 1 3 0 2");
    expect(t_ladder(), "ladder", 0, "0 1 4 2 5 3 6 7");
    expect(t_ladder(), "ladder", 5, "5 1 4 6 0 2 7 3");
    expect(t_slide12(), "slide12 (directed)", 0, "0 1 3 4 2");
    expect(t_slide12(), "slide12 (directed)", 2, "2 0 1 3 4");
    expect(t_slide12(), "slide12 (directed)", 4, "4");
    Graph parts = t_graph(6, false, {{0, 1}, {2, 3}, {3, 4}});
    expect(parts, "two parts", 2, "2 3 4");
    expect(parts, "two parts", 5, "5");
    return t_result("ex24_graph_bfs");
}
