# CSE 211 — Midterm Practice 1

> Toplam 100 puan · Önerilen süre 90 dk · Cevapları kağıda yaz, sonra `cevaplar/cevap-anahtari.md` ile kontrol et.
>
> Ortak varsayımlar (hocanın sınavındaki gibi):
> - `pop()` ve `dequeue()` çıkarılan elemanı **döndürür**.
> - `Stack`: `push(x)`, `pop()`, `isEmpty()` · `Queue`: `enqueue(x)`, `dequeue()`, `isEmpty()`, `size()`
> - `struct Node { int data; Node *next; };`
> - Her `____` bir boşluk; numarası satır sonundaki `// (n)`.

---

**Question 1 (15 points)** The function below reverses the **last K** elements of the queue. Fill in the blanks (...). Suppose that the `dequeue()` and `pop()` functions return the item to be removed.

Example: `1, 2, 3, 4, 5, 6   K=3 → 1, 2, 3, 6, 5, 4`

```cpp
void reverseLastK(Queue &q, int k) {
    Stack s;
    int n = q.size();
    for (int i = 0; i < ____; i++)          // (1)
        q.enqueue( ____ );                  // (2)
    for (int i = 0; i < k; i++)
        s.push( ____ );                     // (3)
    while ( ____ )                          // (4)
        q.enqueue(s.pop());
}
```

---

**Question 2 (15 points)** The function below inserts `x` to the **bottom** of the stack. The order of the other items must not change. Fill in the blanks (...).

Example (top → bottom): `4, 3, 2   x=9 → 4, 3, 2, 9`

```cpp
void insertBottom(Stack &st, int x) {
    Stack temp;
    while (!st.isEmpty())
        temp.push( ____ );                  // (1)
    ____ ;                                  // (2)
    while ( ____ )                          // (3)
        st.push( ____ );                    // (4)
}
```

---

**Question 3 (20 points)** The function below inserts `value` into a **sorted** (ascending) linked list and returns the new head. Fill in the blanks (...).

Example: `2 → 5 → 8`, insert 6 ⇒ `2 → 5 → 6 → 8` · insert 1 ⇒ `1 → 2 → 5 → 8`

```cpp
Node* insertSorted(Node* head, int value) {
    Node* newPtr = new Node;
    newPtr->data = value;
    Node* prev = NULL;
    Node* cur = head;
    while (cur != NULL && ____ ) {          // (1)
        prev = ____ ;                       // (2)
        cur = cur->next;
    }
    newPtr->next = ____ ;                   // (3)
    if (prev == NULL)
        head = ____ ;                       // (4)
    else
        ____ ;                              // (5)
    return head;
}
```

---

**Question 4 (15 points)** Below is an **array-based (circular)** queue implementation. Fill in the blanks (...).

```cpp
const int MAX_QUEUE = 5;
class Queue {
public:
    Queue();
    bool isEmpty() const;
    bool enqueue(int newItem);
    bool dequeue(int &queueFront);
private:
    int items[MAX_QUEUE];
    int front, back, count;
};

Queue::Queue() : front(0), back(MAX_QUEUE - 1), count(0) {}

bool Queue::isEmpty() const { return count == 0; }

bool Queue::enqueue(int newItem) {
    if ( ____ )                             // (1)
        return false;
    back = ____ ;                           // (2)
    items[back] = newItem;
    ____ ;                                  // (3)
    return true;
}

bool Queue::dequeue(int &queueFront) {
    if (isEmpty())
        return false;
    queueFront = ____ ;                     // (4)
    front = ____ ;                          // (5)
    --count;
    return true;
}
```

---

**Question 5 (15 points)** The function below deletes the node pointed by `cur` from a **doubly linked list** (`struct DNode { int data; DNode *prev; DNode *next; };`). The list is not circular and has no dummy node. You are supposed to write the C++ code for the missing case.

```cpp
void deleteNode(DNode *&head, DNode *cur) {
    if (cur == NULL) return;
    if (cur == head) {
        head = cur->next;
        if (head != NULL)
            head->prev = NULL;
    }
    // MISSING CASE
    delete cur;
}
```

---

**Question 6 (20 points)** The function below checks whether a string is a **palindrome** by using a queue and a stack (both hold `char`). Fill in the blanks (...).

Example: `"racecar" → true`, `"abca" → false`

```cpp
bool isPalindrome(string str) {
    Queue q;
    Stack s;
    for (int i = 0; i < str.length(); i++) {
        ____ ;                              // (1)
        ____ ;                              // (2)
    }
    bool same = true;
    while ( ____ && same) {                 // (3)
        char a = q.dequeue();
        char b = ____ ;                     // (4)
        if ( ____ )                         // (5)
            same = false;
    }
    return same;
}
```
