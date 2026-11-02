#include "helpers.h"
#include "../rendu/ex21_circular_list_queue.cpp"

static_assert(sizeof(Queue) == sizeof(void*), "Queue must have only backPtr as data member");

static std::string order(Queue& q) {
    std::string out;
    QueueItemType v;
    for (int guard = 0; guard < 10000 && q.dequeue(v); guard++) out += std::to_string(v) + " ";
    return out;
}

int main() {
    QueueItemType v = -1;
    Queue q;
    t_eq(q.isEmpty(), true, "new queue isEmpty()");
    t_eq(q.dequeue(), false, "dequeue() on empty queue");
    t_eq(q.dequeue(v), false, "dequeue(v) on empty queue");
    t_eq(q.getFront(v), false, "getFront(v) on empty queue");
    t_eq(v, -1, "dequeue/getFront on empty queue must not change v");

    q.enqueue(7);
    t_eq(q.isEmpty(), false, "isEmpty() after enqueue(7)");
    q.getFront(v);
    t_eq(v, 7, "getFront with one item");
    t_eq(q.dequeue(), true, "dequeue() with one item");
    t_eq(q.isEmpty(), true, "isEmpty() after removing the only item");

    q.enqueue(1); q.enqueue(2); q.enqueue(3);
    q.getFront(v);
    t_eq(v, 1, "getFront after enqueue 1 2 3");
    q.dequeue(v);
    t_eq(v, 1, "dequeue(v) after enqueue 1 2 3");
    q.getFront(v);
    t_eq(v, 2, "getFront after one dequeue");
    q.enqueue(4);
    {
        Queue copy(q);
        t_eq(order(copy), std::string("2 3 4 "), "copy constructor keeps the order");
        copy.enqueue(50);
    }
    t_eq(order(q), std::string("2 3 4 "), "dequeue all (copy must not share nodes)");
    t_eq(q.isEmpty(), true, "isEmpty() at the end");

    Queue empty;
    Queue emptyCopy(empty);
    t_eq(emptyCopy.isEmpty(), true, "copy of an empty queue is empty");

    Queue left;                        // destructor must free a non-empty queue
    for (int i = 0; i < 20; i++) left.enqueue(i);

    Queue r;
    int next = 0, expected = 0;
    bool inOrder = true;
    for (int round = 0; round < 50; round++) {
        for (int k = 0; k < 4; k++) r.enqueue(next++);
        for (int k = 0; k < 3; k++) {
            r.dequeue(v);
            if (v != expected++) inOrder = false;
        }
    }
    t_eq(inOrder, true, "FIFO order kept over 50 rounds of enqueue 4 / dequeue 3");
    return t_result("ex21_circular_list_queue");
}
