#include "g_helpers.h"
#include "../rendu/ex38_count_paths.cpp"

static void expect(const Graph& g, const std::string& name, int from, int to, int paths) {
    t_eq(g.countPaths(from, to), paths,
         name + ".countPaths(" + std::to_string(from) + ", " + std::to_string(to) + ")");
}

int main() {
    Graph diamond = t_graph(5, true, {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}});
    expect(diamond, "diamond", 0, 4, 2);
    expect(diamond, "diamond", 0, 3, 2);
    expect(diamond, "diamond", 1, 4, 1);
    expect(diamond, "diamond", 4, 0, 0);
    expect(diamond, "diamond", 3, 3, 1);
    expect(diamond, "diamond", 1, 2, 0);

    Graph chain = t_graph(4, true, {{0, 1}, {1, 2}, {2, 3}});
    expect(chain, "chain", 0, 3, 1);
    expect(chain, "chain", 3, 0, 0);

    Graph none = t_graph(3, true, {});
    expect(none, "no edges", 0, 2, 0);
    expect(none, "no edges", 1, 1, 1);

    // every edge i -> j with i < j
    Graph full = t_graph(5, true, {{0, 1}, {0, 2}, {0, 3}, {0, 4}, {1, 2}, {1, 3}, {1, 4},
                                   {2, 3}, {2, 4}, {3, 4}});
    expect(full, "all forward edges", 0, 4, 8);
    expect(full, "all forward edges", 1, 4, 4);
    expect(full, "all forward edges", 0, 1, 1);

    // two diamonds in a row
    Graph twice = t_graph(7, true, {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {3, 5}, {4, 6}, {5, 6}});
    expect(twice, "two diamonds", 0, 6, 4);
    expect(twice, "two diamonds", 3, 6, 2);

    // steps of 1 or 2: i -> i+1 and i -> i+2
    Graph steps = t_graph(10, true, {{0, 1}, {0, 2}, {1, 2}, {1, 3}, {2, 3}, {2, 4}, {3, 4}, {3, 5},
                                     {4, 5}, {4, 6}, {5, 6}, {5, 7}, {6, 7}, {6, 8}, {7, 8}, {7, 9},
                                     {8, 9}});
    expect(steps, "steps of 1 or 2", 0, 9, 55);
    expect(steps, "steps of 1 or 2", 5, 9, 5);

    Graph apart = t_graph(4, true, {{0, 1}, {2, 3}});
    expect(apart, "two parts", 0, 3, 0);
    return t_result("ex38_count_paths");
}
