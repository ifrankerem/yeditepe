// Helpers for ex23 .. ex27: build the test graphs.
#ifndef G_HELPERS_H
#define G_HELPERS_H

#include <utility>
#include "helpers.h"
#include "../include/graph.h"

inline Graph t_graph(int n, bool directed, std::initializer_list<std::pair<int, int>> edges) {
    Graph g(n, directed);
    for (const auto& e : edges) g.addEdge(e.first, e.second);
    return g;
}

// Slide 8 example, vertices 1..5 renamed to 0..4.
inline Graph t_slide8() { return t_graph(5, false, {{0, 1}, {0, 2}, {0, 3}, {1, 4}, {2, 3}, {3, 4}}); }
// Slide 12 example (directed), vertices 1..5 renamed to 0..4.
inline Graph t_slide12() { return t_graph(5, true, {{0, 1}, {0, 3}, {1, 4}, {3, 4}, {2, 0}, {3, 2}}); }
//  0 - 1 - 2 - 3
//  |   |       |
//  4 - 5 - 6 - 7
inline Graph t_ladder() {
    return t_graph(8, false, {{0, 1}, {0, 4}, {1, 2}, {1, 5}, {2, 3}, {4, 5}, {5, 6}, {6, 7}, {3, 7}});
}

#endif
