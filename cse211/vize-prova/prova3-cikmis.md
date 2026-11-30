# CSE 211 — Midterm Practice 3 (ÇIKMIŞ SINAV)

> Bu prova, fotoğraftaki çıkmış sınavın birebir kopyası. Toplam 100 puan · Önerilen süre 90 dk.
>
> Not: Question 4'ün üst kısmı (soru metni, fonksiyon başlığı, `mid` hesabı) fotoğrafta görünmüyordu. O kısım koddaki mantığa göre tamamlandı; boşluklar ve alt kısım aynen sınavdaki gibi.

---

**Question 1 (15 points)** The function on the left reverses the first K elements, skips the next K, then repeats the same. Fill in the blanks (...). Suppose that the `dequeue()` and `pop()` functions return the item to be removed.

Example: `1, 2, 3, 4, 5, 6, 7, 8, 9   K=3 → 3, 2, 1, 4, 5, 6, 9, 8, 7`

```cpp
void reverseAlternateK(Queue &q, int k) {
    Stack s;
    int n = q.size();
    bool rev = true;
    while (n > 0) {
        int count = k;
        if (rev) {
            for (int i = 0; i < count; i++)
                s.push( ____ );                 // (1)
            while (!s.isEmpty())
                q.enqueue( ____ );              // (2)
        } else {
            for (int i = 0; i < count; i++)
                q.enqueue( ____ );              // (3)
        }
        rev = !rev;
        n -= count;
    }
}
```

---

**Question 2 (15 points)** The function below rotates the queue so the last K elements move to the front. Fill in the blanks (...). Suppose that the `dequeue()` function returns the item to be removed.

Example: `1, 2, 3, 4, 5, 6   K=3 → 4, 5, 6, 1, 2, 3`

```cpp
void rotateRight(Queue &q, int k) {
    int n = q.size();
    k = k % n;
    int shift = n - k;

    for (int i = 0; i < ____; i++) {        // (1)
        int x = ____ ;                      // (2)
        ____ ;                              // (3)
    }
}
```

---

**Question 3 (20 points)** Delete every duplicate item from a sorted linked list. Fill in the blanks (...).

```cpp
Node* removeDuplicates(Node* head) {
    if (head == NULL) return NULL;
    Node* cur = head;
    while ( ____ ) {                        // (1)
        if (cur->data == ____ ) {           // (2)
            Node* dup = cur->next;
            cur->next = ____ ;              // (3)
            delete ____ ;                   // (4)
        } else
            cur = cur->next;
    }
    return head;
}
```

---

**Question 4 (15 points)** *(üst kısım yeniden kurgulandı)* The function below removes the **middle** element of the queue. Fill in the blanks (...). Suppose that the `dequeue()` function returns the item to be removed.

Example: `1, 2, 3, 4, 5 → 1, 2, 4, 5`

```cpp
void removeMiddle(Queue &q) {
    int n = q.size();
    int mid = (n + 1) / 2;
    Queue temp;
    for (int i = 1; i < mid; i++)
        temp.enqueue( ____ );               // (1)
    ____ ;                                  // (2)
    while (!q.isEmpty())
        temp.enqueue( ____ );               // (3)
    while (!temp.isEmpty())
        q.enqueue(temp.dequeue());
}
```

---

**Question 5 (15 points)** The function below removes the first node from a circular list. You are supposed to write the C++ code for the missing case.

```cpp
bool function(Node *last){
    if(last==NULL){
        cout<<"List is empty"<<endl;
        return false;
    }
    Node *head=last->next;
    if(head==last){
        delete head;
        last=NULL;
    }
    // MISSING CASE
    return true;
}
```

---

**Question 6 (20 points)** The function below is supposed to find and remove the lowest item in the stack. Fill in the blanks (...). Suppose that the `pop()` function returns the value of the item to be removed.

```cpp
int delete_lowest(Stack st) {
    Stack temp;
    int minimum = MAX;
    while (!st.isEmpty()) {
        ____ ;                              // (1)
        if (element < minimum)
            minimum = element;
        ____ ;                              // (2)
    }
    while (!temp.isEmpty()) {
        ____ ;                              // (3)
        if (element != minimum)
            ____ ;                          // (4)
    }
    return minimum;
}
```
