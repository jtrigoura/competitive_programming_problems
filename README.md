# Competitive programming

Solutions to problems from UVa, LeetCode, Codeforces and local contests, in C++, Java and C, with tests.

Every UVa, LeetCode and Codeforces solution is available in C, C++ and Java.

**Browse by platform**

- [`uva`](uva): judge-ready solutions, by topic
- [`leetcode`](leetcode): solutions with a test program for each language
- [`codeforces`](codeforces): judge-ready solutions

**Browse by language**

- [`c`](c): all of the above in C, plus a few separate solutions
- [`cpp`](cpp): all of the above in C++
- [`java`](java): all of the above in Java, plus separate solutions written as small, reusable methods

The platform folders hold the originals and the tests. After changing a solution there, run `python sync_languages.py` to update the language folders.

## UVa by topic

45 UVa problems in C, C++ and Java, grouped like the chapters of *Competitive Programming 3*. Each folder has `main.c`, `main.cpp`, `Main.java` and a small test, and all three programs read standard input and write standard output the way the judge expects.

### Data structures

| Problem | Approach |
| --- | --- |
| [10038 - Jolly Jumpers](uva/data-structures/10038-jolly-jumpers) | Mark every absolute difference in a boolean table, then check that 1..n-1 all appear. |
| [11995 - I Can Guess the Data Structure!](uva/data-structures/11995-guess-the-data-structure) | Run all three structures side by side and drop each one as soon as it returns the wrong element. |
| [12532 - Interval Product](uva/data-structures/12532-interval-product) | Only the sign matters, so keep a segment tree of -1, 0 and 1 with products in the inner nodes. |
| [11402 - Ahoy, Pirates!](uva/data-structures/11402-ahoy-pirates) | Segment tree with lazy propagation. Pending operations are 0 = none, 1 = set, 2 = clear, 3 = flip. |
| [11235 - Frequent Values](uva/data-structures/11235-frequent-values) | The array is sorted, so equal values form runs. Handle the two partial runs directly and use a sparse table over the full runs between them. |
| [11503 - Virtual Friends](uva/data-structures/11503-virtual-friends) | Union-find that keeps the size of each set, with a map from names to ids. |

### Problem solving paradigms

| Problem | Approach |
| --- | --- |
| [750 - 8 Queens Chess Problem](uva/paradigms/750-eight-queens) | Backtracking one column at a time, skipping any branch that ignores the fixed queen. |
| [10341 - Solve It](uva/paradigms/10341-solve-it) | The function never increases on [0, 1], so check the signs at both ends and bisect. |
| [410 - Station Balance](uva/paradigms/410-station-balance) | Greedy. Pad with empty specimens up to 2C, sort by mass, then pair the lightest with the heaviest. |
| [11292 - The Dragon of Loowater](uva/paradigms/11292-dragon-of-loowater) | Greedy. Sort both lists and give each head the shortest knight who can still cut it. |
| [10020 - Minimal Coverage](uva/paradigms/10020-minimal-coverage) | Greedy interval covering. From the current point, always take the reachable segment that ends furthest right. |

### Dynamic programming

| Problem | Approach |
| --- | --- |
| [108 - Maximum Sum](uva/dynamic-programming/108-maximum-sum) | Fix a pair of rows, squash the rows between them into column sums, and run Kadane. O(n^3). |
| [481 - What Goes Up](uva/dynamic-programming/481-what-goes-up) | Longest increasing subsequence in O(n log n), with parent links to rebuild the one that ends last. |
| [674 - Coin Change](uva/dynamic-programming/674-coin-change) | Count the ways with an unbounded knapsack, one coin type at a time. |
| [562 - Dividing Coins](uva/dynamic-programming/562-dividing-coins) | Subset sum. Find the reachable total closest to half of the money. |
| [10003 - Cutting Sticks](uva/dynamic-programming/10003-cutting-sticks) | Interval DP. The cost of a piece is its length plus the cheapest way to split it at one of its cuts. |
| [10496 - Collecting Beepers](uva/dynamic-programming/10496-collecting-beepers) | Travelling salesman with a bitmask DP over the visited beepers and Manhattan distances. |
| [11450 - Wedding Shopping](uva/dynamic-programming/11450-wedding-shopping) | Track which amounts of money left are reachable after buying each garment. |

### Graphs

| Problem | Approach |
| --- | --- |
| [572 - Oil Deposits](uva/graphs/572-oil-deposits) | Flood fill in eight directions, counting how many times a new fill starts. |
| [11504 - Dominos](uva/graphs/11504-dominos) | Order the tiles by DFS finish time, then knock them over from the last finished to the first. Every new start is a source component. |
| [315 - Network](uva/graphs/315-network) | Count articulation points with Tarjan's low-link values. |
| [796 - Critical Links](uva/graphs/796-critical-links) | Find bridges with Tarjan's low-link values, then print them in sorted order. |
| [10305 - Ordering Tasks](uva/graphs/10305-ordering-tasks) | Topological sort with Kahn's algorithm. Any valid order is accepted. |
| [11624 - Fire!](uva/graphs/11624-fire) | Multi-source BFS for the fire, then BFS for Joe, who may only enter a cell before the fire does. |
| [558 - Wormholes](uva/graphs/558-wormholes) | Bellman-Ford from star 0. If an edge still relaxes after n - 1 rounds, there is a negative cycle. |
| [821 - Page Hopping](uva/graphs/821-page-hopping) | Floyd-Warshall for all pairs, then average the distances between the pages in use. |
| [11631 - Dark Roads](uva/graphs/11631-dark-roads) | The savings are the total road length minus the minimum spanning tree, found with Kruskal. |
| [10048 - Audiophobia](uva/graphs/10048-audiophobia) | Minimax paths with a Floyd-Warshall that keeps the smallest possible loudest street. |
| [820 - Internet Bandwidth](uva/graphs/820-internet-bandwidth) | Maximum flow with Edmonds-Karp. Each link adds capacity in both directions. |
| [10080 - Gopher II](uva/graphs/10080-gopher-ii) | Bipartite matching between gophers and the holes they can reach in time, with augmenting paths. |

### Math

| Problem | Approach |
| --- | --- |
| [100 - The 3n + 1 problem](uva/math/100-3n-plus-1) | Simulate each number in the range and remember the cycle lengths already computed. |
| [543 - Goldbach's Conjecture](uva/math/543-goldbachs-conjecture) | Sieve the primes, then take the smallest odd prime a for which n - a is also prime. |
| [374 - Big Mod](uva/math/374-big-mod) | Modular exponentiation by repeated squaring. |
| [10104 - Euclid Problem](uva/math/10104-euclid-problem) | Extended Euclid, which already gives the pair with the smallest |X| + |Y|. |
| [495 - Fibonacci Freeze](uva/math/495-fibonacci-freeze) | Precompute the first 5000 Fibonacci numbers with big integers. The C and C++ versions store 18 digits per limb. |
| [10229 - Modular Fibonacci](uva/math/10229-modular-fibonacci) | Raise the Fibonacci matrix to the n-th power, with every product taken modulo 2^m. |

### Strings

| Problem | Approach |
| --- | --- |
| [10405 - Longest Common Subsequence](uva/strings/10405-longest-common-subsequence) | Classic LCS table. Lines are read whole because they may contain spaces or be empty. |
| [11475 - Extend to Palindrome](uva/strings/11475-extend-to-palindrome) | Use KMP to match the reversed string against the text. What matches at the end is the longest palindromic suffix. |
| [455 - Periodic Strings](uva/strings/455-periodic-strings) | Try each period that divides the length, from the shortest up. |
| [10298 - Power Strings](uva/strings/10298-power-strings) | The KMP failure function gives the smallest period. It counts only if it divides the length. |

### Computational geometry

| Problem | Approach |
| --- | --- |
| [191 - Intersection](uva/geometry/191-intersection) | The rectangle is solid, so the segment hits it if an endpoint is inside or if it crosses either diagonal. |
| [10195 - The Knights Of The Round Table](uva/geometry/10195-knights-of-the-round-table) | Radius of the inscribed circle: the area from Heron's formula divided by the semiperimeter. |
| [10065 - Useless Tile Packers](uva/geometry/10065-useless-tile-packers) | Compare the area of the polygon with the area of its convex hull (Andrew's monotone chain). |
| [10245 - The Closest Pair Problem](uva/geometry/10245-closest-pair) | Divide and conquer on x, merging by y so the strip check stays linear. O(n log n). |
| [378 - Intersecting Lines](uva/geometry/378-intersecting-lines) | Cross products tell parallel lines from equal ones. Otherwise solve for the point with determinants. |

```bash
python uva/run_tests.py            # everything
python uva/run_tests.py cpp 820    # one language, one problem
```

Needs Python 3, gcc, g++ and a JDK.

## Java

### Graphs

| Solution | Problem |
| --- | --- |
| [`BridgesAndTunnels`](java/src/main/java/practice/graphs/BridgesAndTunnels.java) | Walk between two buildings spending as little time outside as possible, and break ties by the shortest total time. Dijkstra with a (outside, total) pair as the distance. |
| [`DisjointSet`](java/src/main/java/practice/graphs/DisjointSet.java) | Union-find with path compression and union by rank. |
| [`ForwardingEmails`](java/src/main/java/practice/graphs/ForwardingEmails.java) | UVa 12442, Forwarding Emails. Everyone forwards to exactly one person, so the graph is made of cycles with tails. Walking each chain once gives O(n). |
| [`GridRegions`](java/src/main/java/practice/graphs/GridRegions.java) | Two flood fill problems: UVa 11953, Battleships, and UVa 11094, Continents. |
| [`KnightMoves`](java/src/main/java/practice/graphs/KnightMoves.java) | UVa 439, Knight Moves. Breadth-first search on a chessboard. |
| [`MinimumSpanningTree`](java/src/main/java/practice/graphs/MinimumSpanningTree.java) | Kruskal's minimum spanning tree. |
| [`NumberMaze`](java/src/main/java/practice/graphs/NumberMaze.java) | UVa 929, Number Maze. Cheapest path through a grid of costs, by Dijkstra. |
| [`SendingEmail`](java/src/main/java/practice/graphs/SendingEmail.java) | UVa 10986, Sending email. Dijkstra on an undirected graph. |
| [`WeightedGraph`](java/src/main/java/practice/graphs/WeightedGraph.java) | An undirected weighted graph with Dijkstra's shortest path. |
| [`WordTransformation`](java/src/main/java/practice/graphs/WordTransformation.java) | UVa 429, Word Transformation. Change one letter at a time, staying inside the dictionary. |

### Dynamic programming

| Solution | Problem |
| --- | --- |
| [`Fibonacci`](java/src/main/java/practice/dp/Fibonacci.java) | Large Fibonacci numbers by fast doubling, which needs O(log n) steps. |
| [`Knapsack`](java/src/main/java/practice/dp/Knapsack.java) | 0/1 knapsack that also reports which items to take. |
| [`Luggage`](java/src/main/java/practice/dp/Luggage.java) | UVa 10664, Luggage. Can the bags be split into two boots of equal weight? |

### Math

| Solution | Problem |
| --- | --- |
| [`CardShuffle`](java/src/main/java/practice/math/CardShuffle.java) | Deal a deck into piles, then stack the piles back up. How many rounds until the deck is back in its first order? The answer is the least common multiple of the permutation's cycle lengths. |
| [`Combinations`](java/src/main/java/practice/math/Combinations.java) | UVa 369, Combinations. n choose k without overflowing on the way. |
| [`DrazilFactorial`](java/src/main/java/practice/math/DrazilFactorial.java) | Codeforces 515C, Drazil and Factorial. Find the largest number with no 0 or 1 digits whose digit factorials multiply to the same value. |
| [`ReverseAndAdd`](java/src/main/java/practice/math/ReverseAndAdd.java) | UVa 10018, Reverse and Add. Add a number to its reverse until it is a palindrome. |
| [`UnitFractions`](java/src/main/java/practice/math/UnitFractions.java) | UVa 10976, Fractions Again?! Every way to write 1/k as 1/x + 1/y with x >= y. |
| [`VampireNumbers`](java/src/main/java/practice/math/VampireNumbers.java) | Finds numbers that are the product of two factors which together use exactly the same digits. |

### Other

| Solution | Problem |
| --- | --- |
| [`PeskyMosquitoes`](java/src/main/java/practice/misc/PeskyMosquitoes.java) | Catch as many mosquitoes as possible with one round bowl. O(n^3). |
| [`PythonSort`](java/src/main/java/practice/misc/PythonSort.java) | Sort snakes by weight, then by date caught. From the FIU "Burn Your Brain" contest. |
| [`SocialConstraints`](java/src/main/java/practice/misc/SocialConstraints.java) | UVa 11742, Social Constraints. Counts seatings that satisfy every rule, by backtracking. |
| [`WarmUps`](java/src/main/java/practice/misc/WarmUps.java) | Short UVa starter problems. |

### LeetCode

| Solution | Problem |
| --- | --- |
| [`MatrixProblems`](java/src/main/java/practice/leetcode/MatrixProblems.java) | Three LeetCode matrix problems. |

```bash
cd java
mvn test
```

Needs Java 17 or newer and Maven.

## LeetCode and Codeforces

Each link goes to the C++ version. The C and Java versions are next to it with the same name.

| Problem | Approach |
| --- | --- |
| [19 - Remove Nth Node From End of List](leetcode/0019_remove_nth_from_end.hpp) | Two pointers, n nodes apart. |
| [232 - Implement Queue using Stacks](leetcode/0232_queue_using_stacks.hpp) | One stack for input, one for output. |
| [236 - Lowest Common Ancestor of a Binary Tree](leetcode/0236_lowest_common_ancestor.hpp) | The first node with a match on both sides. |
| [572 - Subtree of Another Tree](leetcode/0572_subtree_of_another_tree.hpp) | Compare the trees at every node. |
| [733 - Flood Fill](leetcode/0733_flood_fill.hpp) | Depth-first search. |
| [1360 - Number of Days Between Two Dates](leetcode/1360_days_between_dates.hpp) | Count the days since 1971 for both dates. |
| [3133 - Minimum Array End](leetcode/3133_minimum_array_end.hpp) | Write n - 1 into the zero bits of x. |
| [Codeforces Round 1065 (Div. 3) A](codeforces/round-1065-div3-a.cpp) | Closed formula. |

```bash
cmake -S leetcode -B build
cmake --build build
ctest --test-dir build --output-on-failure

mkdir -p build/java
javac -d build/java leetcode/*.java
java -cp build/java Tests
```

## C

| Solution | Problem |
| --- | --- |
| [`add_two_numbers`](c/add_two_numbers.c) | LeetCode 2, Add Two Numbers |
| [`search_rotated`](c/search_rotated.c) | LeetCode 33 and 81, Search in Rotated Sorted Array |
| [`graph`](c/graph.c) | Path between two nodes of a directed graph, by depth-first search |

```bash
cmake -S c -B build
cmake --build build
ctest --test-dir build --output-on-failure
```
