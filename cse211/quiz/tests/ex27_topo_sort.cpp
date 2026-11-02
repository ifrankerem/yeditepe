#include <sstream>
#include "g_helpers.h"
#include "../rendu/ex27_topo_sort.cpp"

// Accepts any correct order: each vertex exactly once, and u before v for every edge u -> v.
static void expectOrder(const Graph& g, const std::string& name) {
    std::string got = g.topoSort();
    std::string what = name + ".topoSort() returned \"" + got + "\"";
    int n = g.numVertices(), pos[MAX_VERTICES], count = 0;
    for (int i = 0; i < n; i++) pos[i] = -1;
    bool formatOk = got.empty() == (n == 0) && (got.empty() || (got.front() != ' ' && got.back() != ' '))
                    && got.find("  ") == std::string::npos;
    std::istringstream in(got);
    int v;
    while (in >> v) {
        if (v < 0 || v >= n || pos[v] != -1) { formatOk = false; break; }
        pos[v] = count++;
    }
    t_check(formatOk && count == n, what + ": must list every vertex once, separated by one space");
    if (!formatOk || count != n) return;
    for (int a = 0; a < n; a++)
        for (int b = 0; b < n; b++)
            if (g.hasEdge(a, b) && pos[a] > pos[b])
                t_check(false, what + ": edge " + std::to_string(a) + "->" + std::to_string(b) + " but "
                               + std::to_string(b) + " comes first");
}

int main() {
    t_eq(t_graph(4, true, {{3, 2}, {2, 1}, {1, 0}}).topoSort(), std::string("3 2 1 0"), "chain 3->2->1->0");
    expectOrder(t_graph(5, true, {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}}), "diamond");
    expectOrder(t_graph(7, true, {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {5, 4}}), "with isolated 6");
    expectOrder(t_graph(6, true, {{5, 2}, {5, 0}, {4, 0}, {4, 1}, {2, 3}, {3, 1}}), "six vertices");
    expectOrder(t_graph(3, true, {}), "no edges");
    expectOrder(t_graph(1, true, {}), "one vertex");
    t_eq(t_graph(3, true, {{0, 1}, {1, 2}, {2, 0}}).topoSort(), std::string(""), "cycle 0->1->2->0");
    t_eq(t_slide12().topoSort(), std::string(""), "slide12 graph (has cycle 0->3->2->0)");
    t_eq(t_graph(4, true, {{0, 1}, {2, 3}, {3, 2}}).topoSort(), std::string(""), "cycle 2<->3 next to 0->1");
    return t_result("ex27_topo_sort");
}
