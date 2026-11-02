#include "g_helpers.h"
#include "../rendu/ex23_graph_degree.cpp"

static void expect(const Graph& g, const std::string& name, int v, int out, int in) {
    t_eq(g.degree(v), out, name + ".degree(" + std::to_string(v) + ")");
    t_eq(g.inDegree(v), in, name + ".inDegree(" + std::to_string(v) + ")");
}

int main() {
    Graph d = t_slide12();
    expect(d, "slide12", 0, 2, 1);
    expect(d, "slide12", 1, 1, 1);
    expect(d, "slide12", 2, 1, 1);
    expect(d, "slide12", 3, 2, 1);
    expect(d, "slide12", 4, 0, 2);

    Graph u = t_slide8();
    expect(u, "slide8", 0, 3, 3);
    expect(u, "slide8", 3, 3, 3);
    expect(u, "slide8", 4, 2, 2);

    Graph l = t_ladder();
    expect(l, "ladder", 1, 3, 3);
    expect(l, "ladder", 7, 2, 2);

    Graph lonely = t_graph(3, false, {{0, 1}});
    expect(lonely, "lonely", 2, 0, 0);
    return t_result("ex23_graph_degree");
}
