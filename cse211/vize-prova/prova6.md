# CSE 211 — Midterm Practice 6

> Toplam 100 puan · Önerilen süre 90 dk · Eksik kalan slayt konuları: ADT List ile stack/queue, copy constructor, circular doubly list + dummy head, `List::insert`.
>
> Ortak varsayımlar:
> - ADT List: `insert(index, item)`, `remove(index)`, `retrieve(index, item)`, `getLength()`, `isEmpty()`. Pozisyonlar **1**'den başlar.
> - `struct Node { int data; Node *next; };`
> - Her `____` bir boşluk; numarası satır sonundaki `// (n)`.

---

**Question 1 (15 points)** Below is a stack implemented by using the **ADT List** (`aList`). The top of the stack is the **first** item of the list. The list operations are `insert(index, item)`, `remove(index)`, `retrieve(index, item)`, `getLength()` and `isEmpty()`; positions start from 1. Fill in the blanks (...).

```cpp
class Stack {
public:
    bool isEmpty() const;
    bool push(int newItem);
    bool pop(int &stackTop);
private:
    List aList;
};

bool Stack::isEmpty() const {
    return ____ ;                                   // (1)
}

bool Stack::push(int newItem) {
    return aList.insert( ____ , newItem);           // (2)
}

bool Stack::pop(int &stackTop) {
    if (isEmpty())
        return false;
    ____ ;                                          // (3)
    ____ ;                                          // (4)
    return true;
}
```

---

**Question 2 (15 points)** Below is a queue implemented by using the **ADT List** (`aList`). The front of the queue is the **first** item of the list and the back is the **last** item. Fill in the blanks (...).

```cpp
class Queue {
public:
    bool isEmpty() const { return aList.isEmpty(); }
    bool enqueue(int newItem);
    bool dequeue(int &queueFront);
    bool getFront(int &queueFront) const;
private:
    List aList;
};

bool Queue::enqueue(int newItem) {
    return aList.insert( ____ , newItem);           // (1)
}

bool Queue::dequeue(int &queueFront) {
    if ( ____ )                                     // (2)
        return false;
    aList.retrieve( ____ , queueFront);             // (3)
    ____ ;                                          // (4)
    return true;
}

bool Queue::getFront(int &queueFront) const {
    return ____ ;                                   // (5)
}
```

---

**Question 3 (20 points)** Below is the **copy constructor** of the pointer-based ADT List. It must make a **deep copy**: the new list must have its own nodes with the same items. Fill in the blanks (...).

```cpp
List::List(const List &aList) : size(aList.size) {
    if (aList.head == NULL)
        head = NULL;
    else {
        head = new ListNode;
        head->item = ____ ;                                         // (1)
        ListNode *newPtr = head;
        for (ListNode *origPtr = ____ ;                             // (2)
             origPtr != NULL; origPtr = origPtr->next) {
            newPtr->next = ____ ;                                   // (3)
            newPtr = ____ ;                                         // (4)
            newPtr->item = origPtr->item;
        }
        ____ ;                                                      // (5)
    }
}
```

---

**Question 4 (15 points)** Below are two functions of a **circular doubly linked list with a dummy head node** (`struct DNode { int item; DNode *precede; DNode *next; };`). Because the list is circular and has a dummy head, there are **no special cases** (`cur` is never the dummy head). Fill in the blanks (...).

```cpp
// deletes cur
void deleteNode(DNode *cur) {
    ____ = cur->next;                       // (1)
    ____ = cur->precede;                    // (2)
    delete cur;
}

// inserts newPtr before cur
void insertBefore(DNode *cur, DNode *newPtr) {
    newPtr->next = ____ ;                   // (3)
    newPtr->precede = ____ ;                // (4)
    cur->precede = newPtr;
    ____ = newPtr;                          // (5)
}
```

---

**Question 5 (15 points)** Below is the `insert` function of the pointer-based **ADT List**. It inserts `newItem` at position `index` (positions start from 1). `find(i)` returns a pointer to the i-th node. You are supposed to write the C++ code for the missing case.

```cpp
bool List::insert(int index, int newItem) {
    int newLength = getLength() + 1;
    if ((index < 1) || (index > newLength))
        return false;
    ListNode *newPtr = new ListNode;
    size = newLength;
    newPtr->item = newItem;
    if (index == 1) {
        newPtr->next = head;
        head = newPtr;
    }
    // MISSING CASE
    return true;
}
```

---

**Question 6 (20 points)** The function below **merges** two sorted (ascending) queues into one sorted queue. Fill in the blanks (...). Suppose that `dequeue()` returns the item to be removed and `getFront()` returns the front item **without** removing it.

Example: `a: 1, 4, 7   b: 2, 3, 8, 9 → 1, 2, 3, 4, 7, 8, 9`

```cpp
Queue mergeQueues(Queue &a, Queue &b) {
    Queue result;
    while ( ____ ) {                                // (1)
        if (a.getFront() <= b.getFront())
            result.enqueue( ____ );                 // (2)
        else
            result.enqueue( ____ );                 // (3)
    }
    while ( ____ )                                  // (4)
        result.enqueue(a.dequeue());
    while (!b.isEmpty())
        result.enqueue( ____ );                     // (5)
    return result;
}
```
