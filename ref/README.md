# Index

The comment at the top of each file says when to use it and what it costs.

## By problem

| The problem says | Think of | File |
|---|---|---|
| sorted array, pair or triple | two pointers | `array/two_pointers` |
| longest / shortest **subarray** that ... | sliding window | `array/sliding_window` |
| number of subarrays with sum k, negatives | prefix sum + hash map | `array/prefix_sum` |
| next greater, previous smaller, histogram | monotonic stack | `array/monotonic` |
| max of every window | monotonic deque | `array/monotonic` |
| overlapping meetings, bookings | sort, or sweep line | `array/intervals` |
| values are 1..n, O(1) space | the array is its own hash map | `array/in_place` |
| one obvious best step, and no counterexample | greedy | `array/greedy` |
| k-th largest, top k | heap, or quickselect | `structures/heap`, `array/sorting` |
| minimize the maximum, smallest capacity | binary search on the answer | `search/binary_search` |
| list **all** solutions | backtracking | `search/backtracking` |
| **count** them, or find the **best** | DP | `dp/` |
| order or assign all items, n ≤ 20 | bitmask DP | `dp/bitmask` |
| merge neighbors, split a piece, palindromes | interval DP | `dp/interval` |
| two strings | DP on both prefixes | `dp/sequences` |
| move right and down, largest square | grid DP | `dp/grid` |
| numbers up to 10^18 with a digit property | digit DP | `dp/digit` |
| fewest steps, all steps cost 1 | BFS | `graph/traversal` |
| cheapest path | Dijkstra and others | `graph/shortest_path` |
| prerequisites, build order | topological sort | `graph/topological_sort` |
| groups that merge over time | union-find | `structures/dsu` |
| connect everything cheaply | MST | `graph/mst` |
| critical connection | bridges | `graph/connectivity` |
| assign workers to jobs | bipartite matching | `graph/bipartite_matching` |
| range query **and** updates | Fenwick, segment tree | `range_query/` |
| prefixes of many words, maximum XOR | trie | `structures/trie` |
| find a pattern, repeated block | KMP | `string/matching` |
| calculator, nested brackets | one function per rule, or a stack | `string/parsing` |

## By input size

About 10^8 simple steps per second.

| n | Affordable | Typical |
|---|---|---|
| 10 | n! | permutations |
| 20 | 2^n · n | bitmask DP, subsets |
| 40 | 2^(n/2) | meet in the middle |
| 400 | n³ | interval DP, Floyd-Warshall |
| 5,000 | n² | DP on two strings |
| 10^5 to 10^6 | n log n | sort, heap, binary search, trees |
| 10^7 | n | two pointers, hashing, sieve |
| 10^9 and more | log n | binary search, math, matrix power |

## By folder

| File | Contents | LeetCode |
|---|---|---|
| **array/** | | |
| `two_pointers` | 3Sum, trapping rain water | 15, 42 |
| `sliding_window` | longest, shortest, exactly k | 3, 209, 992 |
| `prefix_sum` | hash map, 2D, difference array | 560, 304, 1109 |
| `monotonic` | next greater, histogram, window max | 739, 84, 239 |
| `intervals` | merge, most disjoint, sweep line | 56, 435, 253 |
| `greedy` | jump game, gas station, candy, scheduler | 55, 45, 134, 135, 621 |
| `sorting` | merge, quick, heap, radix, quickselect | 912, 215, 75 |
| `in_place` | rotate, next permutation, missing positive, majority | 189, 31, 41, 169 |
| `matrix` | rotate, spiral, set zeroes, sorted search | 48, 54, 73, 240 |
| **search/** | | |
| `binary_search` | bounds, on the answer, rotated | 34, 875, 33 |
| `backtracking` | subsets, permutations, N-Queens | 90, 47, 39, 51 |
| `meet_in_the_middle` | closest subset sum | 1755 |
| **structures/** | | |
| `dynamic_array` | doubling | |
| `ring_buffer` | growing deque | 622, 641 |
| `linked_list` | reverse, merge sort, cycle, k-group | 206, 148, 142, 25 |
| `stack_queue` | min stack, queue from stacks | 155, 232 |
| `heap` | heap, indexed heap, median | 295 |
| `hash_map` | chaining, open addressing | 706 |
| `lru_cache` | hash map + linked list | 146 |
| `lfu_cache` | frequency buckets | 460 |
| `dsu` | plain, weighted, rollback | 684, 399 |
| `trie` | prefix counts, maximum XOR | 208, 421 |
| `bst` | insert, erase, predecessor | 450, 701 |
| `treap` | balanced, k-th, rank | |
| `skip_list` | ordered set without rotations | 1206 |
| **range_query/** | | |
| `fenwick` | sums, k-th, range add, count smaller | 307, 315 |
| `segment_tree` | any associative operation | 307 |
| `lazy_segment_tree` | range add, sum and max | 732 |
| `sparse_table` | O(1) minimum, no updates | |
| **tree/** | | |
| `traversal` | iterative orders, levels, Morris | 94, 102, 145 |
| `construct` | from two orders, serialize | 105, 297 |
| `lca` | recursive, binary lifting | 236, 1483 |
| `tree_dp` | diameter, path sum, rerooting | 543, 124, 834 |
| `euler_tour` | subtree as a range | |
| **graph/** | | |
| `traversal` | BFS path, multi-source, islands, bipartite | 542, 200, 785 |
| `topological_sort` | Kahn, DFS, longest path | 210, 1136 |
| `shortest_path` | Dijkstra, 0-1, Bellman-Ford, Floyd | 743, 787, 1334 |
| `mst` | Kruskal, Prim | 1135, 1584 |
| `connectivity` | components, bridges, cut vertices | 1192 |
| `euler_path` | Hierholzer | 332 |
| `bipartite_matching` | augmenting paths | |
| `max_flow` | Dinic, min cut | |
| **dp/** | | |
| `linear` | Kadane, robber, word break, stocks | 53, 198, 139, 309 |
| `grid` | path sum, largest square, dungeon | 64, 221, 174 |
| `knapsack` | 0/1, unbounded, bounded, counting | 322, 518, 377 |
| `sequences` | LCS, edit distance | 1143, 72 |
| `lis` | O(n log n), with the sequence | 300, 354 |
| `interval` | cutting a stick, palindromes | 1547, 516 |
| `bitmask` | orders, routes, partitions | 526, 3530, 1986 |
| `monotonic_queue` | window over dp | 1696, 1425 |
| `digit` | all digits different | 2376 |
| **string/** | | |
| `matching` | KMP, Z-function | 28, 459 |
| `rolling_hash` | longest duplicate substring | 1044 |
| `palindrome` | expand, Manacher | 5, 647 |
| `parsing` | calculator, nested decoding | 224, 227, 772, 394 |
| **math/** | | |
| `bits` | tricks, single numbers, submasks | 338, 260, 137 |
| `number_theory` | gcd, power, sieve, binomials | 50, 204 |
| `random` | shuffle, reservoir, weighted pick | 384, 382, 528 |
| `matrix_power` | linear recurrences | 509 |
| `geometry` | cross product, convex hull | 587, 149 |

## Conventions

- 0-indexed, and every range is half-open: `[l, r)`.
- `long long` for sums and distances, `int` elsewhere.

Not included: red-black and B-trees, suffix arrays, heavy-light decomposition,
FFT.
