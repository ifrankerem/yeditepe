# CSE 211 — Midterm Practice 4

> Toplam 100 puan · Önerilen süre 90 dk · Cevapları kağıda yaz, sonra `cevaplar/cevap-anahtari.md` ile kontrol et.
>
> Ortak varsayımlar (hocanın sınavındaki gibi):
> - `pop()` ve `dequeue()` çıkarılan elemanı **döndürür**.
> - `Stack`: `push(x)`, `pop()`, `isEmpty()` · `Queue`: `enqueue(x)`, `dequeue()`, `isEmpty()`, `size()`
> - `struct Node { int data; Node *next; };`
> - Her `____` bir boşluk; numarası satır sonundaki `// (n)`.

---

**Question 1 (15 points)** The function below removes **every K-th** element of the queue. The order of the remaining items must not change. Fill in the blanks (...). Suppose that the `dequeue()` function returns the item to be removed.

Example: `1, 2, 3, 4, 5, 6, 7, 8, 9   K=3 → 1, 2, 4, 5, 7, 8`

```cpp
void removeEveryKth(Queue &q, int k) {
    int n = q.size();
    for (int i = 1; i <= ____ ; i++) {      // (1)
        int x = ____ ;                      // (2)
        if ( ____ )                         // (3)
            ____ ;                          // (4)
    }
}
```

---

**Question 2 (15 points)** Below is an **array-based** stack implementation. `top` is the index of the top item. Fill in the blanks (...).

```cpp
const int MAX_STACK = 50;
class Stack {
public:
    Stack();
    bool isEmpty() const;
    bool push(int newItem);
    bool pop(int &stackTop);
private:
    int items[MAX_STACK];
    int top;
};

Stack::Stack() : top( ____ ) {}                     // (1)

bool Stack::isEmpty() const { return ____ ; }       // (2)

bool Stack::push(int newItem) {
    if ( ____ )                                     // (3)
        return false;
    ____ ;                                          // (4)
    items[top] = newItem;
    return true;
}

bool Stack::pop(int &stackTop) {
    if (isEmpty())
        return false;
    stackTop = ____ ;                               // (5)
    --top;
    return true;
}
```

---

**Question 3 (20 points)** The function below deletes **all** nodes whose data is equal to `key` from an **unsorted** linked list and returns the new head. Fill in the blanks (...).

Example: `3 → 1 → 3 → 2 → 3`, key=3 ⇒ `1 → 2`

```cpp
Node* deleteAll(Node* head, int key) {
    while (head != NULL && ____ ) {         // (1)
        Node* temp = head;
        head = ____ ;                       // (2)
        delete temp;
    }
    if (head == NULL) return NULL;
    Node* prev = head;
    Node* cur = head->next;
    while (cur != NULL) {
        if (cur->data == key) {
            ____ ;                          // (3)
            delete cur;
            cur = ____ ;                    // (4)
        } else {
            prev = cur;
            cur = ____ ;                    // (5)
        }
    }
    return head;
}
```

---

**Question 4 (15 points)** The function below counts the nodes whose data is **greater than** `x` in a **circular** linked list. `last` points to the last node. Fill in the blanks (...).

Example: `5 → 1 → 8 → 3 → (back to 5)`, x=4 ⇒ `2`

```cpp
int countGreater(Node *last, int x) {
    if ( ____ ) return 0;                   // (1)
    int count = 0;
    Node *cur = ____ ;                      // (2)
    do {
        if (cur->data > x)
            count++;
        cur = ____ ;                        // (3)
    } while (cur != ____ );                 // (4)
    return count;
}
```

---

**Question 5 (15 points)** Below is the `remove` function of the pointer-based **ADT List**. It removes the item at position `index` (positions start from 1). `find(i)` returns a pointer to the i-th node. You are supposed to write the C++ code for the missing case.

```cpp
bool List::remove(int index) {
    if ((index < 1) || (index > size))
        return false;
    ListNode *cur;
    if (index == 1) {
        cur = head;
        head = head->next;
    }
    // MISSING CASE
    cur->next = NULL;
    delete cur;
    --size;
    return true;
}
```

---

**Question 6 (20 points)** The function below checks whether the brackets `( ) [ ] { }` in a string are **balanced** by using a stack of `char`. Other characters are ignored. Fill in the blanks (...).

Example: `"{a[(b)c]}" → true`, `"([)]" → false`, `"((" → false`

```cpp
bool isBalanced(string str) {
    Stack s;
    for (int i = 0; i < str.length(); i++) {
        char ch = str[i];
        if (ch == '(' || ch == '[' || ch == '{')
            ____ ;                                  // (1)
        else if (ch == ')' || ch == ']' || ch == '}') {
            if ( ____ ) return false;               // (2)
            char open = ____ ;                      // (3)
            if ((ch == ')' && open != '(') ||
                (ch == ']' && open != '[') ||
                (ch == '}' && open != '{'))
                return ____ ;                       // (4)
        }
    }
    return ____ ;                                   // (5)
}
```
