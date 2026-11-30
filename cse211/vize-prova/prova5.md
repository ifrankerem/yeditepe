# CSE 211 — Midterm Practice 5

> Toplam 100 puan · Önerilen süre 90 dk · Cevapları kağıda yaz, sonra `cevaplar/cevap-anahtari.md` ile kontrol et.
>
> Ortak varsayımlar (hocanın sınavındaki gibi):
> - `pop()` ve `dequeue()` çıkarılan elemanı **döndürür**.
> - `Stack`: `push(x)`, `pop()`, `isEmpty()` · `Queue`: `enqueue(x)`, `dequeue()`, `isEmpty()`, `size()`
> - `struct Node { int data; Node *next; };`
> - Her `____` bir boşluk; numarası satır sonundaki `// (n)`.

---

**Question 1 (15 points)** The function below moves all **even** numbers to the front of the queue. The relative order of the even numbers and of the odd numbers must not change. Fill in the blanks (...). Suppose that the `dequeue()` function returns the item to be removed.

Example: `1, 2, 3, 4, 5, 6 → 2, 4, 6, 1, 3, 5`

```cpp
void evensFirst(Queue &q) {
    Queue odd;
    int n = q.size();
    for (int i = 0; i < n; i++) {
        int x = ____ ;                      // (1)
        if ( ____ )                         // (2)
            q.enqueue(x);
        else
            ____ ;                          // (3)
    }
    while ( ____ )                          // (4)
        q.enqueue(odd.dequeue());
}
```

---

**Question 2 (15 points)** Below is a **pointer-based** (linked) stack implementation. `topPtr` points to the top node. Fill in the blanks (...).

```cpp
class Stack {
public:
    Stack() : topPtr(NULL) {}
    bool isEmpty() const;
    void push(int newItem);
    bool pop(int &stackTop);
private:
    struct StackNode {
        int item;
        StackNode *next;
    };
    StackNode *topPtr;
};

bool Stack::isEmpty() const { return ____ ; }       // (1)

void Stack::push(int newItem) {
    StackNode *newPtr = new StackNode;
    newPtr->item = newItem;
    newPtr->next = ____ ;                           // (2)
    topPtr = ____ ;                                 // (3)
}

bool Stack::pop(int &stackTop) {
    if (isEmpty())
        return false;
    stackTop = topPtr->item;
    StackNode *temp = ____ ;                        // (4)
    topPtr = ____ ;                                 // (5)
    temp->next = NULL;
    delete temp;
    return true;
}
```

---

**Question 3 (20 points)** The function below **merges** two sorted linked lists into one sorted list by using a **dummy head node**. No new node may be created except the dummy. Fill in the blanks (...).

Example: `1 → 4 → 7` and `2 → 3 → 8` ⇒ `1 → 2 → 3 → 4 → 7 → 8`

```cpp
Node* mergeSorted(Node* a, Node* b) {
    Node dummy;
    Node* tail = ____ ;                     // (1)
    while (a != NULL && b != NULL) {
        if (a->data <= b->data) {
            tail->next = a;
            a = ____ ;                      // (2)
        } else {
            tail->next = b;
            b = b->next;
        }
        tail = ____ ;                       // (3)
    }
    if (a != NULL)
        tail->next = ____ ;                 // (4)
    else
        tail->next = b;
    return ____ ;                           // (5)
}
```

---

**Question 4 (15 points)** Below is a queue implemented with a **circular linked list** and only **one** external pointer, `backPtr` (it points to the last node; the front is `backPtr->next`). Fill in the blanks (...). Assume `dequeue()` is never called on an empty queue.

```cpp
class Queue {
public:
    Queue() : backPtr(NULL) {}
    void enqueue(int x);
    int dequeue();
private:
    Node *backPtr;
};

void Queue::enqueue(int x) {
    Node *newPtr = new Node;
    newPtr->data = x;
    if (backPtr == NULL)
        newPtr->next = ____ ;               // (1)
    else {
        newPtr->next = ____ ;               // (2)
        backPtr->next = newPtr;
    }
    backPtr = ____ ;                        // (3)
}

int Queue::dequeue() {
    Node *frontPtr = ____ ;                 // (4)
    int x = frontPtr->data;
    if (frontPtr == backPtr)
        backPtr = NULL;
    else
        backPtr->next = ____ ;              // (5)
    delete frontPtr;
    return x;
}
```

---

**Question 5 (15 points)** The function below inserts `value` into a **sorted doubly linked list** (`struct DNode { int data; DNode *prev; DNode *next; };`). The empty-list case and the insert-to-front case are given. After the loop, the new node must be inserted **after** `cur`. You are supposed to write the C++ code for the missing case.

```cpp
void insertSorted(DNode *&head, int value) {
    DNode *newPtr = new DNode;
    newPtr->data = value;
    newPtr->prev = NULL;
    newPtr->next = NULL;
    if (head == NULL) {
        head = newPtr;
        return;
    }
    if (value <= head->data) {
        newPtr->next = head;
        head->prev = newPtr;
        head = newPtr;
        return;
    }
    DNode *cur = head;
    while (cur->next != NULL && cur->next->data < value)
        cur = cur->next;
    // MISSING CASE
}
```

---

**Question 6 (20 points)** The function below removes the **duplicate** items of an unsorted queue. Only the first occurrence of each item stays and the order must not change. Fill in the blanks (...). Suppose that the `dequeue()` function returns the item to be removed.

Example: `3, 1, 3, 2, 1, 4 → 3, 1, 2, 4`

```cpp
void removeDuplicates(Queue &q) {
    Queue result;
    while (!q.isEmpty()) {
        int x = ____ ;                      // (1)
        result.enqueue(x);
        int n = q.size();
        for (int i = 0; i < n; i++) {
            int y = ____ ;                  // (2)
            if ( ____ )                     // (3)
                ____ ;                      // (4)
        }
    }
    while ( ____ )                          // (5)
        q.enqueue(result.dequeue());
}
```
