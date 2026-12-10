# CSE 211 Lab Quiz (42 tarzı)

Konular: linked list, stack, queue (Chapter 4, 6, 7), graph, tree. 50 egzersiz, 13 seviye.

| Seviye | Egzersiz |
|--------|----------|
| 0 | `ex00_sum_list`, `ex01_nth_from_end` |
| 1 | `ex02_delete_all`, `ex03_stack` |
| 2 | `ex04_balanced`, `ex05_circular_queue` |
| 3 | `ex06_merge_sorted`, `ex07_dlist` |
| 4 (20 Ekim lab sınavı, `official_labs/lab1`) | `ex08_insert_after_max`, `ex09_remove_not_in`, `ex10_new_minimums` |
| 5 (lab 2 tahmini: stack/queue) | `ex11_stack_reverse`, `ex12_queue_move_to_front`, `ex13_reverse_queue`, `ex14_queue_remove_all` |
| 6 (27 Ekim lab, template stack, `official_labs/lab2`) | `ex15_sorted_insert`, `ex16_count_unique`, `ex17_stack_palindrome` |
| 7 (lab 3 tahmini: queue) | `ex18_queue_rotate`, `ex19_interleave`, `ex20_reverse_first_k`, `ex21_circular_list_queue`, `ex22_same_halves` |
| 7b (lab 3 tahmini, lab formatı: template queue) | `ex28_queue_insert_sorted`, `ex29_remove_every_kth`, `ex30_queue_palindrome` |
| 7c (LeetCode tarzı queue) | `ex31_ticket_time`, `ex32_find_winner`, `ex33_lunch_line`, `ex34_binary_numbers`, `ex35_senate` |
| 7d (3 Kasım lab, `official_labs/lab3`) | `ex36_queue_union`, `ex37_fill_gaps` |
| 8 (graph, henüz anlatılmadı) | `ex23_graph_degree`, `ex24_graph_bfs`, `ex25_graph_dfs`, `ex26_graph_components`, `ex27_topo_sort` |
| 8b (graph, recursion) | `ex38_count_paths` |
| 9 (tree, 7 Aralık lab) | `ex39_count_at_level`, `ex40_max_width`, `ex41_is_complete` |
| 9b (binary tree) | `ex42_same_tree`, `ex43_symmetric`, `ex44_one_child` |
| 9c (BST) | `ex45_kth_smallest`, `ex46_count_in_range`, `ex47_delete_node` |
| 9d (AVL) | `ex48_is_avl`, `ex49_rotate`, `ex50_avl_insert` |

## Nasıl çalışılır

1. `subjects/exNN_*.txt` dosyasını oku.
2. Çözümünü `rendu/exNN_*.cpp` dosyasına yaz (isim aynen subject'teki gibi).
3. Notlandır:

```
./grade.sh ex00     # tek egzersiz
./grade.sh all      # hepsi, sonunda skor
./grade.sh lab1     # sadece bir resmi lab (lab1, lab2, lab3)
```

Resmi lab soruları ayrı klasörde: `official_labs/lab1`, `lab2`, `lab3`. Her birinin kendi `subjects/`, `rendu/`, `tests/` klasörü var. O sorunun çözümünü o lab'ın `rendu/` klasörüne yaz, örneğin `official_labs/lab3/rendu/ex36_queue_union.cpp`. `#include "../include/..."` satırları aynen çalışır (`include` oraya link).

## Kurallar

- `main()` yazma, grader'ın kendi `main`'i var.
- Derleme: `g++ -std=c++17 -Wall -Wextra -Werror`. Kullanılmayan değişken bile KO.
- `<stack>`, `<queue>`, `<vector>`, `<list>`, `<algorithm>` ve benzerleri yasak. Yapıları kendin yaz. (`ex10` vector döndürdüğü için orada `<vector>` serbest.)
- `ex08`-`ex10`: `include/linked_list.h` içindeki `LinkedList` class'ı hazır, sadece istenen member function'ı yaz.
- `ex11`-`ex14`: `include/stack_queue.h` içindeki pointer-based `Stack` ve `Queue` hazır (slayttakiyle aynı). `ex13` member değil, sadece public operasyonları kullan.
- `ex15`-`ex17`: `include/tstack.h` içindeki template `Stack<T>` hazır. `ex15` ve `ex17` member function (class içinde declare edilmiş), `ex16` normal fonksiyon. Sadece `push`, `pop`, `getTop`, `isEmpty` kullan.
- `ex18`-`ex22`: `include/tqueue.h` içindeki template `Queue<T>` hazır. `ex18` member function (pointer'larla relink, `new`/`delete` yok). `ex19`, `ex20`, `ex22` normal fonksiyon, sadece public operasyonlar (`ex20` ayrıca `tstack.h`). `ex21` class'ı sıfırdan yaz (tek `backPtr`, circular list).
- `ex28`-`ex30`: lab formatında queue soruları, yine `include/tqueue.h`. `ex28` ve `ex30` member function: sadece `enqueue`, `dequeue`, `getFront`, `isEmpty` (dosyada `frontPtr`/`backPtr` geçerse KO). `ex28` sadece `<` kullanmalı, grader sadece `<`'si olan bir tip ile test ediyor. `ex29` normal fonksiyon. `ex30` ayrıca `tstack.h`, queue sonunda eski haline dönmeli. Numaraları 28'den başlıyor ama `all` sırasında graph'tan önce gelir.
- `ex31`-`ex35`: LeetCode tarzı queue problemleri (2073, 1823, 1700, binary sayılar, 649). Normal fonksiyon, `Queue<...>` ile çöz (dosyada `Queue<` geçmezse KO). `ex33` ayrıca `tstack.h`. `ex35` diğerlerinden biraz zor.
- `ex36`-`ex37`: 3 Kasım lab soruları. Sadece `enqueue`, `dequeue`, `getFront`, `isEmpty`, `size`. `ex36`: iki `Queue<char>`'ın tekrarsız birleşimi, sadece result queue oluşturmak serbest. `ex37`: sıralı `Queue<int>`'teki boşlukları doldur, hiç yeni queue yok. İkisinde de `Stack`, dizi, pointer, `new` geçerse KO (`//` yorumları sayılmaz).
- `ex23`-`ex27`: `include/graph.h` içindeki adjacency matrix `Graph` hazır, sadece istenen member function'ı yaz. `ex24` BFS'i `Queue<int>` ile, `ex25` DFS'i `Stack<int>` ile yap. `ex27` her doğru topological sırayı kabul eder.
- `ex38`: DAG'de iki vertex arasındaki path sayısı, recursion ile. Dosyada `Queue` ya da `Stack` geçerse ya da `countPaths` kendini çağırmazsa KO.
- `ex39`-`ex50`: `include/tree.h` içindeki pointer-based `TreeNode` hazır (slayttaki ve hocanın tree örneklerindekiyle aynı). Normal fonksiyon yaz. `countNodes`, `height`, `search`, `insert`, `isBST`, `destroyTree` hazır, aynı isimle kendi fonksiyonunu yazma. Level order için `Queue<TreeNode*>`. Önceki egzersizin fonksiyonu lazımsa (`ex40`, `ex50`) dosyana kopyala. `ex47` silinen node'u `delete` etmeli (valgrind).
- `valgrind` ile leak kontrolü var: `new` ile açtığın her şeyi `delete` et.
- Her testin 10 saniye süresi var. Sonsuz döngüde KO (timeout) alırsın.
- 42 kuralı: bir egzersizden OK almadan sıradakine geçme. Notlara bakmadan çözmeye çalış.
