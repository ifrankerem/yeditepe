# Cevap Anahtarı — CSE 211 Vize Provaları

> Bu cevapların hepsi `dogrulama.cpp` içinde çalıştırılıp test edildi:
> `g++ -std=c++17 -Wall -Wno-sign-compare dogrulama.cpp -o /tmp/d && /tmp/d`
>
> Puanlama ipucu: Boşluk başına puan = soru puanı / boşluk sayısı. Eşdeğer yazımlar kabul (`n - k` yerine `shift` gibi).

---

## Prova 1

**Q1 reverseLastK** — (1) `n - k` · (2) `q.dequeue()` · (3) `q.dequeue()` · (4) `!s.isEmpty()`
Fikir: İlk `n-k` elemanı sona döndür, kuyruğun önüne son K eleman gelir. Onları stack'e at, ters sırayla geri ekle.
Tuzak: (1)'e `k` yazmak. O zaman ilk K eleman ters çevrilir.

**Q2 insertBottom** — (1) `st.pop()` · (2) `st.push(x)` · (3) `!temp.isEmpty()` · (4) `temp.pop()`
Fikir: Stack'i boşalt (temp ters tutar), x'i boş stack'e koy (en alta düşer), temp'i geri dök. İki kez ters çevirmek sırayı korur.

**Q3 insertSorted** — (1) `value > cur->data` · (2) `cur` · (3) `cur` · (4) `newPtr` · (5) `prev->next = newPtr`
Slayttaki prev/cur kalıbı. `prev == NULL` ise yeni düğüm başa gelir (boş liste de bu durum).

**Q4 array queue** — (1) `count == MAX_QUEUE` · (2) `(back + 1) % MAX_QUEUE` · (3) `++count` · (4) `items[front]` · (5) `(front + 1) % MAX_QUEUE`
Tuzak: `% MAX_QUEUE` unutulursa dizinin sonundan başa dönülmez (circular olmaz). Doluluk `front`/`back` ile değil `count` ile anlaşılır.

**Q5 doubly delete — MISSING CASE**
```cpp
else {
    cur->prev->next = cur->next;
    if (cur->next != NULL)
        cur->next->prev = cur->prev;
}
```
Tuzak 1: `else` yazmamak. O zaman ilk düğüm silinirken `cur->prev` NULL olur, çöker.
Tuzak 2: Son düğümde `cur->next` NULL'dır. `if` kontrolü olmadan `cur->next->prev` çöker.

**Q6 isPalindrome** — (1) `q.enqueue(str[i])` · (2) `s.push(str[i])` · (3) `!q.isEmpty()` · (4) `s.pop()` · (5) `a != b`
Fikir (slayttaki örnek): Queue karakterleri baştan, stack sondan verir. Hepsi eşitse palindrom. (1) ile (2)'nin sırası fark etmez.

---

## Prova 2

**Q1 interleave** — (1) `q.dequeue()` · (2) `!temp.isEmpty()` · (3) `temp.dequeue()` · (4) `q.dequeue()`
İz: q=`1..8` → temp=`1 2 3 4`, q=`5 6 7 8`. Her turda temp'ten bir, q'nun önünden bir eleman sona eklenir.
Tuzak: (3) ile (4)'ün yerini değiştirmek. O zaman `5,1,6,2,...` çıkar.

**Q2 printBinary** — (1) `n > 0` · (2) `n % 2` · (3) `n / 2` · (4) `s.pop()`
Kalanlar ters sırada üretilir. Stack ters çevirdiği için doğru sırada basılır. 13: kalanlar 1,0,1,1 → `1101`.

**Q3 reverse** — (1) `cur != NULL` · (2) `cur->next` · (3) `prev` · (4) `cur` · (5) `prev`
Tuzak: (5)'e `cur` ya da `head` yazmak. Döngü bitince `cur` NULL'dır, yeni baş `prev`.

**Q4 pointer queue** — (1) `frontPtr` · (2) `backPtr->next` · (3) `frontPtr == backPtr` · (4) `frontPtr->next` · (5) `delete tempPtr`
Slayttaki kod. Tek eleman kalınca (3) iki pointer'ı birden NULL yapar, yoksa `backPtr` silinmiş düğümü gösterir.

**Q5 circular insertFront — MISSING CASE**
```cpp
else {
    newPtr->next = last->next;
    last->next = newPtr;
}
```
`last` değişmez, çünkü son düğüm aynı kalır. Tuzak: `last = newPtr` yazmak. Bu, başa değil **sona** ekleme olur.

**Q6 sortStack** — (1) `input.pop()` · (2) `tmp.getTop() > x` · (3) `tmp.pop()` · (4) `tmp.push(x)`
Fikir: tmp hep sıralı kalır (en büyük tepede). x'ten büyük olanlar geçici olarak input'a geri döner, sonra tekrar doğru yere yerleşir.

---

## Prova 3 (çıkmış)

**Q1 reverseAlternateK** — (1) `q.dequeue()` · (2) `s.pop()` · (3) `q.dequeue()`
Not: Sınavdaki kod `int count = k;` diyor. n, k'nın katı değilse son grupta fazla eleman işlenir, sonuç bozulur. Doğrusu `int count = (n < k) ? n : k;`. Sınavda boşlukları doldurman yeterli.

**Q2 rotateRight** — (1) `shift` · (2) `q.dequeue()` · (3) `q.enqueue(x)`
Son K'yı öne almak = ilk `n-k` elemanı sona göndermek.

**Q3 removeDuplicates (sorted)** — (1) `cur->next != NULL` · (2) `cur->next->data` · (3) `dup->next` · (4) `dup`
Tuzak: (1)'e `cur != NULL` yazmak. Son düğümde `cur->next->data` NULL erişimi olur.
Silme olunca `cur` ilerlemez, çünkü yeni `cur->next` de kopya olabilir (`3,3,3`).

**Q4 removeMiddle** — (1) `q.dequeue()` · (2) `q.dequeue()` · (3) `q.dequeue()`
(2) ortadaki elemanı alır ve hiçbir yere koymaz. Silme budur.

**Q5 circular removeFirst — MISSING CASE**
```cpp
else {
    last->next = head->next;
    delete head;
}
```
Tuzak: `else` yazmamak. Tek düğüm durumunda `delete head` sonrası kod devam eder ve silinmiş düğüme erişir.
Not: `last` değerle (by value) geçtiği için `last=NULL` çağırana yansımaz. Doğrusu `Node *&last`. Hocaya sorulursa bunu söylemek artı puan olabilir.

**Q6 delete_lowest** — (1) `int element = st.pop()` · (2) `temp.push(element)` · (3) `int element = temp.pop()` · (4) `st.push(element)`
(1) ve (3)'te `int` gerekli: ilk döngüdeki `element` o döngünün bloğunda kalır, ikinci döngüde yoktur. (Fonksiyon başında `int element;` diye bir satır olsaydı `int` yazmazdın.)
Notlar: İki kez ters çevrildiği için kalanların sırası korunur. Minimumun **bütün** kopyaları silinir. `Stack st` değerle geçtiği için çağırandaki stack değişmez; doğrusu `Stack &st`.

---

## Prova 4

**Q1 removeEveryKth** — (1) `n` · (2) `q.dequeue()` · (3) `i % k != 0` · (4) `q.enqueue(x)`
Tuzak: (1)'e `q.size()` yazmak. Döngü içinde boyut değişir, tur sayısı kayar. `n` önceden sabitlendi.

**Q2 array stack** — (1) `-1` · (2) `top < 0` · (3) `top >= MAX_STACK - 1` · (4) `++top` · (5) `items[top]`
Tuzak: (3)'e `top == MAX_STACK` yazmak. `top` bir index'tir, en fazla `MAX_STACK - 1` olur.

**Q3 deleteAll** — (1) `head->data == key` · (2) `head->next` · (3) `prev->next = cur->next` · (4) `prev->next` · (5) `cur->next`
Baştaki eşleşmeler ayrı silinir (prev yok). Silmeden sonra `prev` ilerlemez.
Tuzak: (4)'e `cur->next` yazmak. `cur` silindi, artık ona erişilemez.

**Q4 countGreater (circular)** — (1) `last == NULL` · (2) `last->next` · (3) `cur->next` · (4) `last->next`
Slayttaki do-while kalıbı. `while` değil `do-while` kullanılır, çünkü başlangıçta `cur == last->next` zaten doğrudur.

**Q5 List::remove — MISSING CASE**
```cpp
else {
    ListNode *prev = find(index - 1);
    cur = prev->next;
    prev->next = cur->next;
}
```
Slayttaki kod. Tuzak: `cur = find(index)` yazıp `prev`'i bağlamamak. Liste kopar.

**Q6 isBalanced** — (1) `s.push(ch)` · (2) `s.isEmpty()` · (3) `s.pop()` · (4) `false` · (5) `s.isEmpty()`
(2): kapatma var ama açan yok (`")("`). (5): sonda açık kalan var mı (`"(("`).

---

## Prova 5

**Q1 evensFirst** — (1) `q.dequeue()` · (2) `x % 2 == 0` · (3) `odd.enqueue(x)` · (4) `!odd.isEmpty()`
n turdan sonra q'da sadece çiftler kalır (sırayla). Tekler arkaya eklenir.

**Q2 linked stack** — (1) `topPtr == NULL` · (2) `topPtr` · (3) `newPtr` · (4) `topPtr` · (5) `topPtr->next`
Tuzak: (2) ile (3)'ün sırasını ters yapmak. Önce `topPtr = newPtr` olursa eski tepe kaybolur.

**Q3 mergeSorted** — (1) `&dummy` · (2) `a->next` · (3) `tail->next` · (4) `a` · (5) `dummy.next`
Dummy düğüm "liste boşken ilk eleman" özel durumunu ortadan kaldırır (slayttaki dummy head fikri). `dummy` pointer değil, nesne. Bu yüzden `&dummy` ve `dummy.next` yazılır.

**Q4 circular-list queue** — (1) `newPtr` · (2) `backPtr->next` · (3) `newPtr` · (4) `backPtr->next` · (5) `frontPtr->next`
Tek pointer yeter, çünkü ön eleman her zaman `backPtr->next`.

**Q5 doubly insertSorted — MISSING CASE**
```cpp
newPtr->next = cur->next;
newPtr->prev = cur;
if (cur->next != NULL)
    cur->next->prev = newPtr;
cur->next = newPtr;
```
Tuzak: `cur->next = newPtr` satırını en başa yazmak. O zaman eski `cur->next` kaybolur. Son satırda olmalı.
Sona ekleme durumunda `cur->next` NULL'dır. `if` olmadan çöker.

**Q6 removeDuplicates (queue)** — (1) `q.dequeue()` · (2) `q.dequeue()` · (3) `y != x` · (4) `q.enqueue(y)` · (5) `!result.isEmpty()`
Her turda önden bir eleman alınır, kalan kuyruk bir tur döndürülerek o elemanın kopyaları atılır.

---

## Prova 6

**Q1 stack via ADT List**: (1) `aList.isEmpty()` · (2) `1` · (3) `aList.retrieve(1, stackTop)` · (4) `aList.remove(1)`
Stack'in tepesi listenin 1. pozisyonu, yani push başa ekler, pop baştan siler. Bu yüzden listeyi gezmek gerekmez.
Tuzak: (3) ile (4)'ün sırasını değiştirmek. Önce silersen sonra okuduğun eleman yanlış olur.

**Q2 queue via ADT List**: (1) `aList.getLength() + 1` · (2) `aList.isEmpty()` (`isEmpty()` da kabul) · (3) `1` · (4) `aList.remove(1)` · (5) `aList.retrieve(1, queueFront)`
Arkaya eklemek, son elemandan bir sonraki pozisyona eklemek demek. `getLength()` yazarsan yeni eleman son elemanın **önüne** girer.

**Q3 copy constructor**: (1) `aList.head->item` · (2) `aList.head->next` · (3) `new ListNode` · (4) `newPtr->next` · (5) `newPtr->next = NULL`
İlk düğüm döngüden önce kopyalandığı için döngü ikinci düğümden başlar.
Tuzak: (3)'e `origPtr` yazmak. O zaman iki liste aynı düğümleri paylaşır (shallow copy) ve birinde yapılan değişiklik diğerini de bozar. Deep copy, her düğüm için `new` demektir.
(5) unutulursa son düğümün `next`'i çöp değer kalır ve liste nerede bittiğini bilemez.

**Q4 circular doubly + dummy head**: (1) `cur->precede->next` · (2) `cur->next->precede` · (3) `cur` · (4) `cur->precede` · (5) `newPtr->precede->next`
Slayttaki kod. Dummy head ve circular yapı sayesinde `cur->precede` ve `cur->next` hiçbir zaman NULL olmaz, bu yüzden `if` gerekmez.
Tuzak: (5)'e `cur->precede->next` yazmak. Bir önceki satırda `cur->precede` zaten `newPtr` yapıldı, yani bu `newPtr->next = newPtr` olur. Eski önceki düğüme artık sadece `newPtr->precede` ile ulaşılır.

**Q5 List::insert — MISSING CASE**
```cpp
else {
    ListNode *prev = find(index - 1);
    newPtr->next = prev->next;
    prev->next = newPtr;
}
```
Slayttaki kod. Tuzak: iki satırın sırasını değiştirmek. Önce `prev->next = newPtr` yazarsan eski `prev->next`'i kaybedersin.

**Q6 mergeQueues**: (1) `!a.isEmpty() && !b.isEmpty()` · (2) `a.dequeue()` · (3) `b.dequeue()` · (4) `!a.isEmpty()` · (5) `b.dequeue()`
(1)'de `&&` olmalı: `getFront()` iki kuyruğa da bakıyor, biri boşsa çöker. `||` yazmak senin tekrar eden hatan olan "devam koşulu" sorusu: döngü ikisi de doluyken devam eder.
İlk döngüden sonra en fazla bir kuyrukta eleman kalır, son iki döngü kalanları olduğu gibi ekler.
