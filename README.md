# Competitive programming

Solutions to problems from UVa, LeetCode, Codeforces and local contests. Every Java solution is a small, reusable method, and both the Java and the C code have tests.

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
