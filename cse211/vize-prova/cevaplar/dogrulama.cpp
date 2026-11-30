// Checks every answer in cevap-anahtari.md by running the filled-in code.
// Run: g++ -std=c++17 -Wall -Wno-sign-compare dogrulama.cpp -o /tmp/dogrulama && /tmp/dogrulama
#include <cassert>
#include <climits>
#include <deque>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

const int MAX = INT_MAX;
typedef vector<int> V;

// Exam convention: pop() and dequeue() return the removed item.
template <class T> struct StackT {
    vector<T> v;
    void push(T x) { v.push_back(x); }
    T pop() { T x = v.back(); v.pop_back(); return x; }
    T getTop() const { return v.back(); }
    bool isEmpty() const { return v.empty(); }
};
template <class T> struct QueueT {
    deque<T> d;
    void enqueue(T x) { d.push_back(x); }
    T dequeue() { T x = d.front(); d.pop_front(); return x; }
    bool isEmpty() const { return d.empty(); }
    int size() const { return d.size(); }
};
typedef StackT<int> Stack;
typedef QueueT<int> Queue;

struct Node { int data; Node *next; };
struct DNode { int data; DNode *prev; DNode *next; };

Queue makeQ(V v) { Queue q; for (int x : v) q.enqueue(x); return q; }
V qv(const Queue &q) { return V(q.d.begin(), q.d.end()); }
Stack makeS(V topToBottom) { Stack s; for (int i = (int)topToBottom.size() - 1; i >= 0; i--) s.push(topToBottom[i]); return s; }
V sv(const Stack &s) { return V(s.v.rbegin(), s.v.rend()); }  // top -> bottom
Node *makeL(V v) { Node *h = NULL; for (int i = (int)v.size() - 1; i >= 0; i--) h = new Node{v[i], h}; return h; }
V lv(Node *h) { V r; for (; h; h = h->next) r.push_back(h->data); return r; }
Node *makeC(V v) {  // circular list, returns last
    Node *h = makeL(v);
    if (!h) return NULL;
    Node *last = h;
    while (last->next) last = last->next;
    last->next = h;
    return last;
}
V cv(Node *last) {
    V r;
    if (!last) return r;
    Node *c = last->next;
    do { r.push_back(c->data); c = c->next; } while (c != last->next);
    return r;
}
DNode *makeD(V v) {
    DNode *h = NULL, *t = NULL;
    for (int x : v) { DNode *n = new DNode{x, t, NULL}; if (t) t->next = n; else h = n; t = n; }
    return h;
}
V dv(DNode *h) {  // also checks every prev link
    V r; DNode *p = NULL;
    for (; h; h = h->next) { assert(h->prev == p); r.push_back(h->data); p = h; }
    return r;
}
DNode *nthD(DNode *h, int i) { while (i--) h = h->next; return h; }

// ============================ PROVA 1 ============================
namespace p1 {
void reverseLastK(Queue &q, int k) {
    Stack s;
    int n = q.size();
    for (int i = 0; i < n - k; i++)       // (1)
        q.enqueue(q.dequeue());           // (2)
    for (int i = 0; i < k; i++)
        s.push(q.dequeue());              // (3)
    while (!s.isEmpty())                  // (4)
        q.enqueue(s.pop());
}
void insertBottom(Stack &st, int x) {
    Stack temp;
    while (!st.isEmpty())
        temp.push(st.pop());              // (1)
    st.push(x);                           // (2)
    while (!temp.isEmpty())               // (3)
        st.push(temp.pop());              // (4)
}
Node *insertSorted(Node *head, int value) {
    Node *newPtr = new Node;
    newPtr->data = value;
    Node *prev = NULL;
    Node *cur = head;
    while (cur != NULL && value > cur->data) {  // (1)
        prev = cur;                             // (2)
        cur = cur->next;
    }
    newPtr->next = cur;                         // (3)
    if (prev == NULL)
        head = newPtr;                          // (4)
    else
        prev->next = newPtr;                    // (5)
    return head;
}
namespace aq {
const int MAX_QUEUE = 5;
class Queue {
public:
    Queue() : front(0), back(MAX_QUEUE - 1), count(0) {}
    bool isEmpty() const { return count == 0; }
    bool enqueue(int newItem) {
        if (count == MAX_QUEUE)              // (1)
            return false;
        back = (back + 1) % MAX_QUEUE;       // (2)
        items[back] = newItem;
        ++count;                             // (3)
        return true;
    }
    bool dequeue(int &queueFront) {
        if (isEmpty())
            return false;
        queueFront = items[front];           // (4)
        front = (front + 1) % MAX_QUEUE;     // (5)
        --count;
        return true;
    }
private:
    int items[MAX_QUEUE];
    int front, back, count;
};
}
void deleteNode(DNode *&head, DNode *cur) {
    if (cur == NULL) return;
    if (cur == head) {
        head = cur->next;
        if (head != NULL)
            head->prev = NULL;
    }
    else {  // MISSING CASE
        cur->prev->next = cur->next;
        if (cur->next != NULL)
            cur->next->prev = cur->prev;
    }
    delete cur;
}
bool isPalindrome(string str) {
    QueueT<char> q;
    StackT<char> s;
    for (int i = 0; i < str.length(); i++) {
        q.enqueue(str[i]);                   // (1)
        s.push(str[i]);                      // (2)
    }
    bool same = true;
    while (!q.isEmpty() && same) {           // (3)
        char a = q.dequeue();
        char b = s.pop();                    // (4)
        if (a != b)                          // (5)
            same = false;
    }
    return same;
}
void test() {
    Queue q = makeQ({1, 2, 3, 4, 5, 6}); reverseLastK(q, 3); assert(qv(q) == V({1, 2, 3, 6, 5, 4}));
    q = makeQ({1, 2, 3}); reverseLastK(q, 3); assert(qv(q) == V({3, 2, 1}));
    Stack s = makeS({4, 3, 2}); insertBottom(s, 9); assert(sv(s) == V({4, 3, 2, 9}));
    s = Stack(); insertBottom(s, 9); assert(sv(s) == V({9}));
    assert(lv(insertSorted(makeL({2, 5, 8}), 6)) == V({2, 5, 6, 8}));
    assert(lv(insertSorted(makeL({2, 5, 8}), 1)) == V({1, 2, 5, 8}));
    assert(lv(insertSorted(makeL({2, 5, 8}), 9)) == V({2, 5, 8, 9}));
    assert(lv(insertSorted(NULL, 7)) == V({7}));
    aq::Queue a; int x;
    for (int i = 1; i <= 5; i++) assert(a.enqueue(i));
    assert(!a.enqueue(6));
    assert(a.dequeue(x) && x == 1); assert(a.dequeue(x) && x == 2);
    assert(a.enqueue(6) && a.enqueue(7));  // wraps around
    for (int e : {3, 4, 5, 6, 7}) assert(a.dequeue(x) && x == e);
    assert(!a.dequeue(x));
    DNode *h = makeD({1, 2, 3, 4});
    deleteNode(h, nthD(h, 1)); assert(dv(h) == V({1, 3, 4}));
    deleteNode(h, nthD(h, 2)); assert(dv(h) == V({1, 3}));   // last node
    deleteNode(h, h); assert(dv(h) == V({3}));
    deleteNode(h, h); assert(h == NULL);
    assert(isPalindrome("racecar") && isPalindrome("abba") && !isPalindrome("abca") && isPalindrome(""));
}
}

// ============================ PROVA 2 ============================
namespace p2 {
void interleave(Queue &q) {
    int half = q.size() / 2;
    Queue temp;
    for (int i = 0; i < half; i++)
        temp.enqueue(q.dequeue());          // (1)
    while (!temp.isEmpty()) {               // (2)
        q.enqueue(temp.dequeue());          // (3)
        q.enqueue(q.dequeue());             // (4)
    }
}
string toBinary(int n) {
    ostringstream cout;  // stands in for std::cout so the output can be checked
    Stack s;
    if (n == 0) { cout << 0; return cout.str(); }
    while (n > 0) {                         // (1)
        s.push(n % 2);                      // (2)
        n = n / 2;                          // (3)
    }
    while (!s.isEmpty())
        cout << s.pop();                    // (4)
    return cout.str();
}
Node *reverse(Node *head) {
    Node *prev = NULL;
    Node *cur = head;
    while (cur != NULL) {                   // (1)
        Node *nextNode = cur->next;         // (2)
        cur->next = prev;                   // (3)
        prev = cur;                         // (4)
        cur = nextNode;
    }
    return prev;                            // (5)
}
namespace pq {
class Queue {
public:
    Queue() : backPtr(NULL), frontPtr(NULL) {}
    bool isEmpty() const { return backPtr == NULL; }
    bool enqueue(int newItem) {
        QueueNode *newPtr = new QueueNode;
        newPtr->item = newItem;
        newPtr->next = NULL;
        if (isEmpty())
            frontPtr = newPtr;              // (1)
        else
            backPtr->next = newPtr;         // (2)
        backPtr = newPtr;
        return true;
    }
    bool dequeue() {
        if (isEmpty())
            return false;
        QueueNode *tempPtr = frontPtr;
        if (frontPtr == backPtr) {          // (3)
            frontPtr = NULL;
            backPtr = NULL;
        }
        else
            frontPtr = frontPtr->next;      // (4)
        tempPtr->next = NULL;
        delete tempPtr;                     // (5)
        return true;
    }
    int front() const { return frontPtr->item; }  // test helper only
private:
    struct QueueNode { int item; QueueNode *next; };
    QueueNode *backPtr;
    QueueNode *frontPtr;
};
}
Node *insertFront(Node *last, int value) {
    Node *newPtr = new Node;
    newPtr->data = value;
    if (last == NULL) {
        newPtr->next = newPtr;
        last = newPtr;
    }
    else {  // MISSING CASE
        newPtr->next = last->next;
        last->next = newPtr;
    }
    return last;
}
Stack sortStack(Stack input) {
    Stack tmp;
    while (!input.isEmpty()) {
        int x = input.pop();                       // (1)
        while (!tmp.isEmpty() && tmp.getTop() > x) // (2)
            input.push(tmp.pop());                 // (3)
        tmp.push(x);                               // (4)
    }
    return tmp;
}
void test() {
    Queue q = makeQ({1, 2, 3, 4, 5, 6, 7, 8}); interleave(q); assert(qv(q) == V({1, 5, 2, 6, 3, 7, 4, 8}));
    q = makeQ({1, 2}); interleave(q); assert(qv(q) == V({1, 2}));
    assert(toBinary(13) == "1101" && toBinary(0) == "0" && toBinary(1) == "1" && toBinary(8) == "1000");
    assert(lv(reverse(makeL({1, 2, 3, 4}))) == V({4, 3, 2, 1}));
    assert(reverse(NULL) == NULL && lv(reverse(makeL({7}))) == V({7}));
    pq::Queue a;
    assert(!a.dequeue());
    a.enqueue(1); a.enqueue(2); assert(a.front() == 1);
    assert(a.dequeue() && a.front() == 2); assert(a.dequeue() && a.isEmpty());
    a.enqueue(3); assert(a.front() == 3);
    Node *last = insertFront(NULL, 3); assert(cv(last) == V({3}));
    last = insertFront(last, 2); last = insertFront(last, 1); assert(cv(last) == V({1, 2, 3}) && last->data == 3);
    assert(sv(sortStack(makeS({3, 1, 4, 2}))) == V({4, 3, 2, 1}));
    assert(sv(sortStack(makeS({2, 2, 1}))) == V({2, 2, 1}));
}
}

// ============================ PROVA 3 (cikmis) ============================
namespace p3 {
void reverseAlternateK(Queue &q, int k) {
    Stack s;
    int n = q.size();
    bool rev = true;
    while (n > 0) {
        int count = k;
        if (rev) {
            for (int i = 0; i < count; i++)
                s.push(q.dequeue());            // (1)
            while (!s.isEmpty())
                q.enqueue(s.pop());             // (2)
        } else {
            for (int i = 0; i < count; i++)
                q.enqueue(q.dequeue());         // (3)
        }
        rev = !rev;
        n -= count;
    }
}
void rotateRight(Queue &q, int k) {
    int n = q.size();
    k = k % n;
    int shift = n - k;
    for (int i = 0; i < shift; i++) {           // (1)
        int x = q.dequeue();                    // (2)
        q.enqueue(x);                           // (3)
    }
}
Node *removeDuplicates(Node *head) {
    if (head == NULL) return NULL;
    Node *cur = head;
    while (cur->next != NULL) {                 // (1)
        if (cur->data == cur->next->data) {     // (2)
            Node *dup = cur->next;
            cur->next = dup->next;              // (3)
            delete dup;                         // (4)
        } else
            cur = cur->next;
    }
    return head;
}
void removeMiddle(Queue &q) {
    int n = q.size();
    int mid = (n + 1) / 2;
    Queue temp;
    for (int i = 1; i < mid; i++)
        temp.enqueue(q.dequeue());              // (1)
    q.dequeue();                                // (2)
    while (!q.isEmpty())
        temp.enqueue(q.dequeue());              // (3)
    while (!temp.isEmpty())
        q.enqueue(temp.dequeue());
}
// Exam signature is (Node *last); a reference is used here so the caller sees last = NULL.
bool removeFirst(Node *&last) {
    if (last == NULL) {
        cout << "List is empty" << endl;
        return false;
    }
    Node *head = last->next;
    if (head == last) {
        delete head;
        last = NULL;
    }
    else {  // MISSING CASE
        last->next = head->next;
        delete head;
    }
    return true;
}
// Exam signature is (Stack st); a reference is used here so the removal can be checked.
int delete_lowest(Stack &st) {
    Stack temp;
    int minimum = MAX;
    while (!st.isEmpty()) {
        int element = st.pop();                 // (1)
        if (element < minimum)
            minimum = element;
        temp.push(element);                     // (2)
    }
    while (!temp.isEmpty()) {
        int element = temp.pop();               // (3)
        if (element != minimum)
            st.push(element);                   // (4)
    }
    return minimum;
}
void test() {
    Queue q = makeQ({1, 2, 3, 4, 5, 6, 7, 8, 9}); reverseAlternateK(q, 3); assert(qv(q) == V({3, 2, 1, 4, 5, 6, 9, 8, 7}));
    q = makeQ({1, 2, 3, 4, 5, 6}); rotateRight(q, 3); assert(qv(q) == V({4, 5, 6, 1, 2, 3}));
    q = makeQ({1, 2, 3, 4, 5}); rotateRight(q, 7); assert(qv(q) == V({4, 5, 1, 2, 3}));
    assert(lv(removeDuplicates(makeL({1, 1, 2, 3, 3, 3}))) == V({1, 2, 3}));
    assert(lv(removeDuplicates(makeL({5}))) == V({5}));
    q = makeQ({1, 2, 3, 4, 5}); removeMiddle(q); assert(qv(q) == V({1, 2, 4, 5}));
    q = makeQ({1, 2, 3, 4, 5, 6}); removeMiddle(q); assert(qv(q) == V({1, 2, 4, 5, 6}));
    Node *last = makeC({1, 2, 3});
    assert(removeFirst(last) && cv(last) == V({2, 3}));
    assert(removeFirst(last) && cv(last) == V({3}));
    assert(removeFirst(last) && last == NULL);
    Stack s = makeS({5, 2, 8, 2, 7});
    assert(delete_lowest(s) == 2 && sv(s) == V({5, 8, 7}));  // order kept, every copy of the minimum removed
}
}

// ============================ PROVA 4 ============================
namespace p4 {
void removeEveryKth(Queue &q, int k) {
    int n = q.size();
    for (int i = 1; i <= n; i++) {          // (1)
        int x = q.dequeue();                // (2)
        if (i % k != 0)                     // (3)
            q.enqueue(x);                   // (4)
    }
}
namespace as {
const int MAX_STACK = 50;
class Stack {
public:
    Stack() : top(-1) {}                    // (1)
    bool isEmpty() const { return top < 0; } // (2)
    bool push(int newItem) {
        if (top >= MAX_STACK - 1)           // (3)
            return false;
        ++top;                              // (4)
        items[top] = newItem;
        return true;
    }
    bool pop(int &stackTop) {
        if (isEmpty())
            return false;
        stackTop = items[top];              // (5)
        --top;
        return true;
    }
private:
    int items[MAX_STACK];
    int top;
};
}
Node *deleteAll(Node *head, int key) {
    while (head != NULL && head->data == key) { // (1)
        Node *temp = head;
        head = head->next;                      // (2)
        delete temp;
    }
    if (head == NULL) return NULL;
    Node *prev = head;
    Node *cur = head->next;
    while (cur != NULL) {
        if (cur->data == key) {
            prev->next = cur->next;             // (3)
            delete cur;
            cur = prev->next;                   // (4)
        } else {
            prev = cur;
            cur = cur->next;                    // (5)
        }
    }
    return head;
}
int countGreater(Node *last, int x) {
    if (last == NULL) return 0;             // (1)
    int count = 0;
    Node *cur = last->next;                 // (2)
    do {
        if (cur->data > x) count++;
        cur = cur->next;                    // (3)
    } while (cur != last->next);            // (4)
    return count;
}
namespace la {
class List {
public:
    List() : size(0), head(NULL) {}
    bool insert(int index, int item) {  // slide version, used to build test lists
        if (index < 1 || index > size + 1) return false;
        ListNode *newPtr = new ListNode{item, NULL};
        if (index == 1) { newPtr->next = head; head = newPtr; }
        else { ListNode *prev = find(index - 1); newPtr->next = prev->next; prev->next = newPtr; }
        ++size;
        return true;
    }
    bool remove(int index) {
        if (index < 1 || index > size) return false;
        ListNode *cur;
        if (index == 1) {
            cur = head;
            head = head->next;
        }
        else {  // MISSING CASE
            ListNode *prev = find(index - 1);
            cur = prev->next;
            prev->next = cur->next;
        }
        cur->next = NULL;
        delete cur;
        --size;
        return true;
    }
    V items() const { V r; for (ListNode *c = head; c; c = c->next) r.push_back(c->item); return r; }
private:
    struct ListNode { int item; ListNode *next; };
    int size;
    ListNode *head;
    ListNode *find(int index) const {
        if (index < 1 || index > size) return NULL;
        ListNode *cur = head;
        for (int skip = 1; skip < index; ++skip) cur = cur->next;
        return cur;
    }
};
}
bool isBalanced(string str) {
    StackT<char> s;
    for (int i = 0; i < str.length(); i++) {
        char ch = str[i];
        if (ch == '(' || ch == '[' || ch == '{')
            s.push(ch);                             // (1)
        else if (ch == ')' || ch == ']' || ch == '}') {
            if (s.isEmpty()) return false;          // (2)
            char open = s.pop();                    // (3)
            if ((ch == ')' && open != '(') ||
                (ch == ']' && open != '[') ||
                (ch == '}' && open != '{'))
                return false;                       // (4)
        }
    }
    return s.isEmpty();                             // (5)
}
void test() {
    Queue q = makeQ({1, 2, 3, 4, 5, 6, 7, 8, 9}); removeEveryKth(q, 3); assert(qv(q) == V({1, 2, 4, 5, 7, 8}));
    q = makeQ({1, 2, 3}); removeEveryKth(q, 1); assert(q.isEmpty());
    as::Stack s; int x;
    assert(s.isEmpty() && !s.pop(x));
    for (int i = 0; i < as::MAX_STACK; i++) assert(s.push(i));
    assert(!s.push(99));
    assert(s.pop(x) && x == as::MAX_STACK - 1);
    assert(lv(deleteAll(makeL({3, 1, 3, 2, 3}), 3)) == V({1, 2}));
    assert(lv(deleteAll(makeL({3, 3, 3}), 3)) == V({}));
    assert(lv(deleteAll(makeL({1, 3, 3, 2}), 3)) == V({1, 2}));
    assert(countGreater(makeC({5, 1, 8, 3}), 4) == 2 && countGreater(NULL, 0) == 0 && countGreater(makeC({9}), 4) == 1);
    la::List l; for (int i = 1; i <= 5; i++) l.insert(i, i * 10);
    assert(l.remove(3) && l.items() == V({10, 20, 40, 50}));
    assert(l.remove(4) && l.items() == V({10, 20, 40}));
    assert(l.remove(1) && l.items() == V({20, 40}));
    assert(!l.remove(5));
    assert(isBalanced("{a[(b)c]}") && !isBalanced("([)]") && !isBalanced("((") && !isBalanced(")(") && isBalanced(""));
}
}

// ============================ PROVA 5 ============================
namespace p5 {
void evensFirst(Queue &q) {
    Queue odd;
    int n = q.size();
    for (int i = 0; i < n; i++) {
        int x = q.dequeue();                // (1)
        if (x % 2 == 0)                     // (2)
            q.enqueue(x);
        else
            odd.enqueue(x);                 // (3)
    }
    while (!odd.isEmpty())                  // (4)
        q.enqueue(odd.dequeue());
}
namespace ls {
class Stack {
public:
    Stack() : topPtr(NULL) {}
    bool isEmpty() const { return topPtr == NULL; } // (1)
    void push(int newItem) {
        StackNode *newPtr = new StackNode;
        newPtr->item = newItem;
        newPtr->next = topPtr;              // (2)
        topPtr = newPtr;                    // (3)
    }
    bool pop(int &stackTop) {
        if (isEmpty())
            return false;
        stackTop = topPtr->item;
        StackNode *temp = topPtr;           // (4)
        topPtr = topPtr->next;              // (5)
        temp->next = NULL;
        delete temp;
        return true;
    }
private:
    struct StackNode { int item; StackNode *next; };
    StackNode *topPtr;
};
}
Node *mergeSorted(Node *a, Node *b) {
    Node dummy;
    Node *tail = &dummy;                    // (1)
    while (a != NULL && b != NULL) {
        if (a->data <= b->data) {
            tail->next = a;
            a = a->next;                    // (2)
        } else {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;                  // (3)
    }
    if (a != NULL)
        tail->next = a;                     // (4)
    else
        tail->next = b;
    return dummy.next;                      // (5)
}
namespace cq {
class Queue {
public:
    Queue() : backPtr(NULL) {}
    bool isEmpty() const { return backPtr == NULL; }
    void enqueue(int x) {
        Node *newPtr = new Node;
        newPtr->data = x;
        if (backPtr == NULL)
            newPtr->next = newPtr;          // (1)
        else {
            newPtr->next = backPtr->next;   // (2)
            backPtr->next = newPtr;
        }
        backPtr = newPtr;                   // (3)
    }
    int dequeue() {
        Node *frontPtr = backPtr->next;     // (4)
        int x = frontPtr->data;
        if (frontPtr == backPtr)
            backPtr = NULL;
        else
            backPtr->next = frontPtr->next; // (5)
        delete frontPtr;
        return x;
    }
private:
    Node *backPtr;
};
}
void insertSortedD(DNode *&head, int value) {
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
    newPtr->next = cur->next;
    newPtr->prev = cur;
    if (cur->next != NULL)
        cur->next->prev = newPtr;
    cur->next = newPtr;
}
void removeDuplicates(Queue &q) {
    Queue result;
    while (!q.isEmpty()) {
        int x = q.dequeue();                // (1)
        result.enqueue(x);
        int n = q.size();
        for (int i = 0; i < n; i++) {
            int y = q.dequeue();            // (2)
            if (y != x)                     // (3)
                q.enqueue(y);               // (4)
        }
    }
    while (!result.isEmpty())               // (5)
        q.enqueue(result.dequeue());
}
void test() {
    Queue q = makeQ({1, 2, 3, 4, 5, 6}); evensFirst(q); assert(qv(q) == V({2, 4, 6, 1, 3, 5}));
    ls::Stack s; int x;
    assert(!s.pop(x));
    s.push(1); s.push(2);
    assert(s.pop(x) && x == 2 && s.pop(x) && x == 1 && s.isEmpty());
    assert(lv(mergeSorted(makeL({1, 4, 7}), makeL({2, 3, 8}))) == V({1, 2, 3, 4, 7, 8}));
    assert(lv(mergeSorted(NULL, makeL({2}))) == V({2}) && mergeSorted(NULL, NULL) == NULL);
    cq::Queue c;
    c.enqueue(1); c.enqueue(2); c.enqueue(3);
    assert(c.dequeue() == 1); c.enqueue(4);
    assert(c.dequeue() == 2 && c.dequeue() == 3 && c.dequeue() == 4 && c.isEmpty());
    c.enqueue(5); assert(c.dequeue() == 5);
    DNode *h = makeD({2, 5, 8});
    insertSortedD(h, 6); assert(dv(h) == V({2, 5, 6, 8}));
    insertSortedD(h, 9); assert(dv(h) == V({2, 5, 6, 8, 9}));
    insertSortedD(h, 1); assert(dv(h) == V({1, 2, 5, 6, 8, 9}));
    DNode *e = NULL; insertSortedD(e, 4); assert(dv(e) == V({4}));
    q = makeQ({3, 1, 3, 2, 1, 4}); removeDuplicates(q); assert(qv(q) == V({3, 1, 2, 4}));
}
}

// ============================ PROVA 6 ============================
namespace p6 {
class List {
public:
    List() : size(0), head(NULL) {}
    List(const List &aList) : size(aList.size) {
        if (aList.head == NULL)
            head = NULL;
        else {
            head = new ListNode;
            head->item = aList.head->item;                      // (1)
            ListNode *newPtr = head;
            for (ListNode *origPtr = aList.head->next;          // (2)
                 origPtr != NULL; origPtr = origPtr->next) {
                newPtr->next = new ListNode;                    // (3)
                newPtr = newPtr->next;                          // (4)
                newPtr->item = origPtr->item;
            }
            newPtr->next = NULL;                                // (5)
        }
    }
    bool isEmpty() const { return size == 0; }
    int getLength() const { return size; }
    bool insert(int index, int newItem) {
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
        else {  // MISSING CASE
            ListNode *prev = find(index - 1);
            newPtr->next = prev->next;
            prev->next = newPtr;
        }
        return true;
    }
    bool remove(int index) {
        if (index < 1 || index > size) return false;
        ListNode *cur;
        if (index == 1) { cur = head; head = head->next; }
        else { ListNode *prev = find(index - 1); cur = prev->next; prev->next = cur->next; }
        cur->next = NULL;
        delete cur;
        --size;
        return true;
    }
    bool retrieve(int index, int &dataItem) const {
        if (index < 1 || index > size) return false;
        dataItem = find(index)->item;
        return true;
    }
    V items() const { V r; for (ListNode *c = head; c; c = c->next) r.push_back(c->item); return r; }
    void set(int index, int v) { find(index)->item = v; }  // test helper: proves the copy is deep
private:
    struct ListNode { int item; ListNode *next; };
    int size;
    ListNode *head;
    ListNode *find(int index) const {
        if (index < 1 || index > getLength()) return NULL;
        ListNode *cur = head;
        for (int skip = 1; skip < index; ++skip) cur = cur->next;
        return cur;
    }
};
class Stack {
public:
    bool isEmpty() const { return aList.isEmpty(); }        // (1)
    bool push(int newItem) { return aList.insert(1, newItem); }  // (2)
    bool pop(int &stackTop) {
        if (isEmpty())
            return false;
        aList.retrieve(1, stackTop);                        // (3)
        aList.remove(1);                                    // (4)
        return true;
    }
private:
    List aList;
};
class Queue {
public:
    bool isEmpty() const { return aList.isEmpty(); }
    bool enqueue(int newItem) {
        return aList.insert(aList.getLength() + 1, newItem); // (1)
    }
    bool dequeue(int &queueFront) {
        if (aList.isEmpty())                                // (2)
            return false;
        aList.retrieve(1, queueFront);                      // (3)
        aList.remove(1);                                    // (4)
        return true;
    }
    bool getFront(int &queueFront) const {
        return aList.retrieve(1, queueFront);               // (5)
    }
private:
    List aList;
};
struct CNode { int item; CNode *precede; CNode *next; };
void deleteNode(CNode *cur) {
    cur->precede->next = cur->next;                         // (1)
    cur->next->precede = cur->precede;                      // (2)
    delete cur;
}
void insertBefore(CNode *cur, CNode *newPtr) {
    newPtr->next = cur;                                     // (3)
    newPtr->precede = cur->precede;                         // (4)
    cur->precede = newPtr;
    newPtr->precede->next = newPtr;                         // (5)
}
V cdv(CNode *head) {  // walks both directions, checks the links agree
    V r;
    for (CNode *c = head->next; c != head; c = c->next) { assert(c->next->precede == c); r.push_back(c->item); }
    V back;
    for (CNode *c = head->precede; c != head; c = c->precede) back.insert(back.begin(), c->item);
    assert(back == r);
    return r;
}
struct QG {  // queue with getFront() returning the value, as Q6 states
    deque<int> d;
    void enqueue(int x) { d.push_back(x); }
    int dequeue() { int x = d.front(); d.pop_front(); return x; }
    int getFront() const { return d.front(); }
    bool isEmpty() const { return d.empty(); }
};
QG mergeQueues(QG &a, QG &b) {
    QG result;
    while (!a.isEmpty() && !b.isEmpty()) {                  // (1)
        if (a.getFront() <= b.getFront())
            result.enqueue(a.dequeue());                    // (2)
        else
            result.enqueue(b.dequeue());                    // (3)
    }
    while (!a.isEmpty())                                    // (4)
        result.enqueue(a.dequeue());
    while (!b.isEmpty())
        result.enqueue(b.dequeue());                        // (5)
    return result;
}
void test() {
    List l;
    assert(l.insert(1, 20) && l.insert(1, 10) && l.insert(3, 40) && l.insert(3, 30));
    assert(l.items() == V({10, 20, 30, 40}) && !l.insert(6, 99) && !l.insert(0, 99));
    List c(l);
    c.set(2, 99);
    assert(c.items() == V({10, 99, 30, 40}) && l.items() == V({10, 20, 30, 40}));
    List one; one.insert(1, 7); assert(List(one).items() == V({7}));
    assert(List(List()).items() == V({}));
    Stack s; int x;
    assert(!s.pop(x));
    s.push(1); s.push(2); s.push(3);
    assert(s.pop(x) && x == 3 && s.pop(x) && x == 2 && s.pop(x) && x == 1 && s.isEmpty());
    Queue q;
    assert(!q.dequeue(x) && !q.getFront(x));
    q.enqueue(1); q.enqueue(2); q.enqueue(3);
    assert(q.getFront(x) && x == 1);
    assert(q.dequeue(x) && x == 1 && q.dequeue(x) && x == 2 && q.dequeue(x) && x == 3 && q.isEmpty());
    CNode *head = new CNode{0, NULL, NULL};
    head->next = head->precede = head;
    for (int v : {1, 2, 4}) insertBefore(head, new CNode{v, NULL, NULL});  // before dummy = at the end
    assert(cdv(head) == V({1, 2, 4}));
    insertBefore(head->next->next->next, new CNode{3, NULL, NULL});       // before 4
    insertBefore(head->next, new CNode{0, NULL, NULL});                   // at the front
    assert(cdv(head) == V({0, 1, 2, 3, 4}));
    deleteNode(head->next); deleteNode(head->precede); deleteNode(head->next->next);
    assert(cdv(head) == V({1, 3}));
    deleteNode(head->next); deleteNode(head->next);
    assert(cdv(head) == V({}) && head->next == head && head->precede == head);
    QG a, b;
    for (int v : {1, 4, 7}) a.enqueue(v);
    for (int v : {2, 3, 8, 9}) b.enqueue(v);
    QG m = mergeQueues(a, b);
    assert(V(m.d.begin(), m.d.end()) == V({1, 2, 3, 4, 7, 8, 9}) && a.isEmpty() && b.isEmpty());
    QG e, f; f.enqueue(5);
    m = mergeQueues(e, f); assert(V(m.d.begin(), m.d.end()) == V({5}));
}
}

int main() {
    p1::test(); p2::test(); p3::test(); p4::test(); p5::test(); p6::test();
    cout << "Tum cevaplar dogru." << endl;
}
