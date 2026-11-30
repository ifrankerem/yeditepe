# CSE 211 — Midterm Practice 2

> Toplam 100 puan · Önerilen süre 90 dk · Cevapları kağıda yaz, sonra `cevaplar/cevap-anahtari.md` ile kontrol et.
>
> Ortak varsayımlar (hocanın sınavındaki gibi):
> - `pop()` ve `dequeue()` çıkarılan elemanı **döndürür**.
> - `Stack`: `push(x)`, `pop()`, `isEmpty()` · `Queue`: `enqueue(x)`, `dequeue()`, `isEmpty()`, `size()`
> - `struct Node { int data; Node *next; };`
> - Her `____` bir boşluk; numarası satır sonundaki `// (n)`.

---

**Question 1 (15 points)** The function below **interleaves** the first half of the queue with the second half. The queue has an even number of items. Fill in the blanks (...). Suppose that the `dequeue()` function returns the item to be removed.

Example: `1, 2, 3, 4, 5, 6, 7, 8 → 1, 5, 2, 6, 3, 7, 4, 8`

```cpp
void interleave(Queue &q) {
    int half = q.size() / 2;
    Queue temp;
    for (int i = 0; i < half; i++)
        temp.enqueue( ____ );               // (1)
    while ( ____ ) {                        // (2)
        q.enqueue( ____ );                  // (3)
        q.enqueue( ____ );                  // (4)
    }
}
```

---

**Question 2 (15 points)** The function below prints the **binary** form of a non-negative integer by using a stack. Fill in the blanks (...).

Example: `13 → 1101`, `8 → 1000`

```cpp
void printBinary(int n) {
    Stack s;
    if (n == 0) {
        cout << 0;
        return;
    }
    while ( ____ ) {                        // (1)
        s.push( ____ );                     // (2)
        n = ____ ;                          // (3)
    }
    while (!s.isEmpty())
        cout << ____ ;                      // (4)
}
```

---

**Question 3 (20 points)** The function below **reverses** a singly linked list and returns the new head. No new node may be created. Fill in the blanks (...).

Example: `1 → 2 → 3 → 4` ⇒ `4 → 3 → 2 → 1`

```cpp
Node* reverse(Node* head) {
    Node* prev = NULL;
    Node* cur = head;
    while ( ____ ) {                        // (1)
        Node* nextNode = ____ ;             // (2)
        cur->next = ____ ;                  // (3)
        prev = ____ ;                       // (4)
        cur = nextNode;
    }
    return ____ ;                           // (5)
}
```

---

**Question 4 (15 points)** Below is a **pointer-based** queue implementation with two external pointers (`frontPtr`, `backPtr`). Fill in the blanks (...).

```cpp
class Queue {
public:
    Queue() : backPtr(NULL), frontPtr(NULL) {}
    bool isEmpty() const { return backPtr == NULL; }
    bool enqueue(int newItem);
    bool dequeue();
private:
    struct QueueNode {
        int item;
        QueueNode *next;
    };
    QueueNode *backPtr;
    QueueNode *frontPtr;
};

bool Queue::enqueue(int newItem) {
    QueueNode *newPtr = new QueueNode;
    newPtr->item = newItem;
    newPtr->next = NULL;
    if (isEmpty())
        ____ = newPtr;                      // (1)
    else
        ____ = newPtr;                      // (2)
    backPtr = newPtr;
    return true;
}

bool Queue::dequeue() {
    if (isEmpty())
        return false;
    QueueNode *tempPtr = frontPtr;
    if ( ____ ) {                           // (3)
        frontPtr = NULL;
        backPtr = NULL;
    }
    else
        frontPtr = ____ ;                   // (4)
    tempPtr->next = NULL;
    ____ ;                                  // (5)
    return true;
}
```

---

**Question 5 (15 points)** The function below inserts a new node to the **front** of a **circular** linked list. `last` points to the last node of the list. You are supposed to write the C++ code for the missing case.

```cpp
Node* insertFront(Node *last, int value) {
    Node *newPtr = new Node;
    newPtr->data = value;
    if (last == NULL) {
        newPtr->next = newPtr;
        last = newPtr;
    }
    // MISSING CASE
    return last;
}
```

---

**Question 6 (20 points)** The function below **sorts** a stack by using one temporary stack. At the end, the largest item must be on the top of the returned stack. Fill in the blanks (...). Suppose that `pop()` returns the item to be removed and `getTop()` returns the top item **without** removing it.

Example (top → bottom): `3, 1, 4, 2 → 4, 3, 2, 1`

```cpp
Stack sortStack(Stack input) {
    Stack tmp;
    while (!input.isEmpty()) {
        int x = ____ ;                              // (1)
        while (!tmp.isEmpty() && ____ )             // (2)
            input.push( ____ );                     // (3)
        ____ ;                                      // (4)
    }
    return tmp;
}
```
