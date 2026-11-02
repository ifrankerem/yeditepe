#include "g_helpers.h"
#include "../rendu/ex26_graph_components.cpp"

int main() {
    t_eq(t_graph(6, false, {{0, 1}, {2, 3}, {3, 4}}).countComponents(), 3, "n 6, edges 0-1 2-3 3-4");
    t_eq(t_slide8().countComponents(), 1, "slide8 graph");
    t_eq(t_ladder().countComponents(), 1, "ladder graph");
    t_eq(t_graph(4, false, {}).countComponents(), 4, "n 4, no edges");
    t_eq(t_graph(1, false, {}).countComponents(), 1, "n 1");
    t_eq(t_graph(7, false, {{6, 0}, {5, 1}, {1, 3}}).countComponents(), 4, "n 7, edges 6-0 5-1 1-3");
    t_eq(t_graph(10, false, {{0, 9}, {9, 4}, {4, 2}, {7, 8}}).countComponents(), 6, "n 10, edges 0-9 9-4 4-2 7-8");
    return t_result("ex26_graph_components");
}
