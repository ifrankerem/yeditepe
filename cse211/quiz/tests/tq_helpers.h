// Helpers for ex18 .. ex20, ex22 and ex28 .. ex30: build and print a template Queue (front first).
#ifndef TQ_HELPERS_H
#define TQ_HELPERS_H

#include "helpers.h"
#include "../include/tqueue.h"

template <class T>
std::string t_tqueue(const Queue<T>& q) {
    Queue<T> copy(q);
    std::string out;
    T x;
    for (int guard = 0; copy.dequeue(x) && guard < 10000; guard++) {
        if (!out.empty()) out += " ";
        if constexpr (std::is_same_v<T, char>) out += x;
        else out += std::to_string(x);
    }
    return "[" + out + "]";
}

template <class T>
void t_tqfill(Queue<T>& q, std::initializer_list<T> frontFirst) {
    for (const T& v : frontFirst) q.enqueue(v);
}

#endif
