# DSA Notes

Problem-by-problem notes. Each folder walks through one problem: progressive hints, the intuition behind it, every approach from brute force to optimal with a complexity breakdown and a step-by-step dry run, a commented C++ solution, and test cases.

**50 problems** · 29 solved · Easy 6 · Medium 32 · Hard 12 · 24 patterns

**How to use these notes:** try the problem first, then open the hints one at a time. Read the intuition and the approaches only after you've made an attempt.

| # | Problem | Platform | Difficulty | Pattern | Optimal | Solution | Solved |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | [0 - 1 Knapsack Problem](gfg/0-1-knapsack-problem0945/) | GeeksforGeeks | Medium |   |   |   | ✅ [C++](gfg/0-1-knapsack-problem0945/my-solution.cpp) |
| 2 | [All Prime Factors in Sorted Order](gfg/prime-factorization/) | GeeksforGeeks | Easy |   |   |   | ✅ [C++](gfg/prime-factorization/my-solution.cpp) |
| 3 | [Apply Discount Every n Orders](leetcode/apply-discount-every-n-orders/) | LeetCode | Medium |   |   |   | ✅ [C++](leetcode/apply-discount-every-n-orders/my-solution.cpp) |
| 4 | [Best Time to Buy and Sell Stock](leetcode/best-time-to-buy-and-sell-stock/) | LeetCode | Easy | Running minimum (one-pass prefix DP) | `O(n)` time, `O(1)` space | [C++](leetcode/best-time-to-buy-and-sell-stock/best-time-to-buy-and-sell-stock.cpp) |   |
| 5 | [Binary Tree Zigzag Level Order Traversal](leetcode/binary-tree-zigzag-level-order-traversal/) | LeetCode | Medium |   |   |   |   |
| 6 | [Check if All A's Appears Before All B's](leetcode/check-if-all-as-appears-before-all-bs/) | LeetCode | Easy |   |   |   | ✅ [C++](leetcode/check-if-all-as-appears-before-all-bs/my-solution.cpp) |
| 7 | [Cherry Pickup II](leetcode/cherry-pickup-ii/) | LeetCode | Hard | 3D DP on (row, j1, j2): two walkers moving in lockstep | `O(rows · cols^2 · 9)` time, `O(cols^2)` space | [C++](leetcode/cherry-pickup-ii/cherry-pickup-ii.cpp) |   |
| 8 | [Climbing Stairs](leetcode/climbing-stairs/) | LeetCode | Easy | 1D DP (Fibonacci recurrence) | `O(n)` time, `O(1)` space | [C++](leetcode/climbing-stairs/climbing-stairs.cpp) |   |
| 9 | [Construct Binary Tree from Preorder and Inorder Traversal](leetcode/construct-binary-tree-from-preorder-and-inorder-traversal/) | LeetCode | Medium |   |   |   |   |
| 10 | [Count Inversions](gfg/inversion-of-array-1587115620/) | GeeksforGeeks | Medium |   |   |   | ✅ [C++](gfg/inversion-of-array-1587115620/my-solution.cpp) |
| 11 | [Count Square Submatrices with All Ones](leetcode/count-square-submatrices-with-all-ones/) | LeetCode | Medium | 2D DP: largest square ending at each cell | `O(m·n)` time, `O(n)` space | [C++](leetcode/count-square-submatrices-with-all-ones/count-square-submatrices-with-all-ones.cpp) |   |
| 12 | [Count Subsets with Sum](gfg/perfect-sum-problem5633/) | GeeksforGeeks | Medium |   |   |   | ✅ [C++](gfg/perfect-sum-problem5633/my-solution.cpp) |
| 13 | [Expression Add Operators](leetcode/expression-add-operators/) | LeetCode | Hard |   |   |   |   |
| 14 | [Find Subtree Sizes After Changes](leetcode/find-subtree-sizes-after-changes/) | LeetCode | Medium | DFS with per-character ancestor state (backtracking), then subtree-size accumulation | `O(n)` time, `O(n)` space | [C++](leetcode/find-subtree-sizes-after-changes/find-subtree-sizes-after-changes.cpp) |   |
| 15 | [Frog Jump](gfg/geek-jump/) | GeeksforGeeks | Medium |   |   |   | ✅ [C++](gfg/geek-jump/my-solution.cpp) |
| 16 | [Geek's Training](gfg/geeks-training/) | GeeksforGeeks | Medium |   |   |   | ✅ [C++](gfg/geeks-training/my-solution.cpp) |
| 17 | [House Robber](leetcode/house-robber/) | LeetCode | Medium | 1D DP on prefixes (pick / skip) | `O(n)` time, `O(1)` space | [C++](leetcode/house-robber/house-robber.cpp) |   |
| 18 | [House Robber II](leetcode/house-robber-ii/) | LeetCode | Medium | 1D take/skip DP, run twice to break the circle | `O(n)` time, `O(1)` space | [C++](leetcode/house-robber-ii/house-robber-ii.cpp) |   |
| 19 | [K-th of Two Sorted Arrays](gfg/k-th-element-of-two-sorted-array1317/) | GeeksforGeeks | Medium |   |   |   |   |
| 20 | [Longest Palindromic Substring](leetcode/longest-palindromic-substring/) | LeetCode | Medium |   |   |   |   |
| 21 | [M-Coloring Problem](gfg/m-coloring-problem-1587115620/) | GeeksforGeeks | Medium | Backtracking (constraint satisfaction) | `O(m^V · V) worst case, heavily pruned in practice` time, `O(V)` space | [C++](gfg/m-coloring-problem-1587115620/m-coloring-problem-1587115620.cpp) | ✅ [C++](gfg/m-coloring-problem-1587115620/my-solution.cpp) |
| 22 | [Match Substring After Replacement](leetcode/match-substring-after-replacement/) | LeetCode | Hard |   |   |   |   |
| 23 | [Max Circular Subarray Sum](gfg/max-circular-subarray-sum-1587115620/) | GeeksforGeeks | Hard |   |   |   |   |
| 24 | [Maximize Consecutive Elements in an Array After Modification](leetcode/maximize-consecutive-elements-in-an-array-after-modification/) | LeetCode | Hard | Sorting + Dynamic Programming | `O(n log n)` time, `O(n)` space | [C++](leetcode/maximize-consecutive-elements-in-an-array-after-modification/maximize-consecutive-elements-in-an-array-after-modification.cpp) |   |
| 25 | [Maximum Subarray With Equal Products](leetcode/maximum-subarray-with-equal-products/) | LeetCode | Easy | Prime-exponent reasoning + sliding window | `O(n)` time, `O(1)` space | [C++](leetcode/maximum-subarray-with-equal-products/maximum-subarray-with-equal-products.cpp) | ✅ [C++](leetcode/maximum-subarray-with-equal-products/my-solution.cpp) |
| 26 | [Median of Two Sorted Arrays](leetcode/median-of-two-sorted-arrays/) | LeetCode | Hard |   |   |   |   |
| 27 | [Minimum Falling Path Sum](leetcode/minimum-falling-path-sum/) | LeetCode | Medium | Grid DP, row by row (free start and end) | `O(n^2)` time, `O(n)` space | [C++](leetcode/minimum-falling-path-sum/minimum-falling-path-sum.cpp) | ✅ [C++](leetcode/minimum-falling-path-sum/my-solution.cpp) |
| 28 | [Minimum Number of Food Buckets to Feed the Hamsters](leetcode/minimum-number-of-food-buckets-to-feed-the-hamsters/) | LeetCode | Medium |   |   |   | ✅ [C++](leetcode/minimum-number-of-food-buckets-to-feed-the-hamsters/my-solution.cpp) |
| 29 | [N-Queens](leetcode/n-queens/) | LeetCode | Hard | Backtracking with constant-time conflict sets | `O(n!) roughly` time, `O(n) besides output` space | [C++](leetcode/n-queens/n-queens.cpp) | ✅ [C++](leetcode/n-queens/my-solution.cpp) |
| 30 | [Network Delay Time](leetcode/network-delay-time/) | LeetCode | Medium | Single-source shortest paths (Dijkstra) | `O(E log E), i.e. O(E log n)` time, `O(n + E)` space | [C++](leetcode/network-delay-time/network-delay-time.cpp) | ✅ [C++](leetcode/network-delay-time/my-solution.cpp) |
| 31 | [Palindrome Partitioning](leetcode/palindrome-partitioning/) | LeetCode | Medium | Backtracking with precomputed palindrome DP table | `O(n · 2^n)` time, `O(n^2) besides output` space | [C++](leetcode/palindrome-partitioning/palindrome-partitioning.cpp) | ✅ [C++](leetcode/palindrome-partitioning/my-solution.cpp) |
| 32 | [Partition Equal Subset Sum](leetcode/partition-equal-subset-sum/) | LeetCode | Medium |   |   |   |   |
| 33 | [Partition Into 2 Subsets with Min Sum Diff](gfg/minimum-sum-partition3317/) | GeeksforGeeks | Hard |   |   |   | ✅ [C++](gfg/minimum-sum-partition3317/my-solution.cpp) |
| 34 | [Permutation Sequence](leetcode/permutation-sequence/) | LeetCode | Hard | Factorial number system (block skipping) | `O(n^2)` time, `O(n)` space | [C++](leetcode/permutation-sequence/permutation-sequence.cpp) | ✅ [C++](leetcode/permutation-sequence/my-solution.cpp) |
| 35 | [Product of the Last K Numbers](leetcode/product-of-the-last-k-numbers/) | LeetCode | Medium | Prefix products reset at zero | `O(1) per add and getProduct (amortised for append)` time, `O(n)` space | [C++](leetcode/product-of-the-last-k-numbers/product-of-the-last-k-numbers.cpp) | ✅ [C++](leetcode/product-of-the-last-k-numbers/my-solution.cpp) |
| 36 | [Rat in Maze](gfg/rat-in-a-maze-problem/) | GeeksforGeeks | Medium |   |   |   | ✅ [C++](gfg/rat-in-a-maze-problem/my-solution.cpp) |
| 37 | [Resulting String After Adjacent Removals](leetcode/resulting-string-after-adjacent-removals/) | LeetCode | Medium |   |   |   | ✅ [C++](leetcode/resulting-string-after-adjacent-removals/my-solution.cpp) |
| 38 | [Rotate Array](leetcode/rotate-array/) | LeetCode | Medium | Array reversal (three reverses) | `O(n)` time, `O(1)` space |   | ✅ [C++](leetcode/rotate-array/my-solution.cpp) |
| 39 | [Smallest String With Swaps](leetcode/smallest-string-with-swaps/) | LeetCode | Medium |   |   |   | ✅ [C++](leetcode/smallest-string-with-swaps/my-solution.cpp) |
| 40 | [Smallest Unique Subarray](leetcode/smallest-unique-subarray/) | LeetCode | Hard | Binary search on answer + rolling hash | `O(n log n)` time, `O(n)` space | [C++](leetcode/smallest-unique-subarray/smallest-unique-subarray.cpp) | ✅ [C++](leetcode/smallest-unique-subarray/my-solution.cpp) |
| 41 | [Sort Items by Groups Respecting Dependencies](leetcode/sort-items-by-groups-respecting-dependencies/) | LeetCode | Hard |   |   |   |   |
| 42 | [Stone Removal Game](leetcode/stone-removal-game/) | LeetCode | Easy | Deterministic game simulation | `O(1)` time, `O(1)` space |   | ✅ [C++](leetcode/stone-removal-game/my-solution.cpp) |
| 43 | [Subset Sum Problem](gfg/subset-sum-problem-1611555638/) | GeeksforGeeks | Medium |   |   |   |   |
| 44 | [Sudoku Solver](leetcode/sudoku-solver/) | LeetCode | Hard | Backtracking with constraint bitmasks | `Exponential worst case, but each node costs O(m) and in practice only a few hundred nodes are explored` time, `O(m) recursion plus 27 integers` space | [C++](leetcode/sudoku-solver/sudoku-solver.cpp) | ✅ [C++](leetcode/sudoku-solver/my-solution.cpp) |
| 45 | [Triangle](leetcode/triangle/) | LeetCode | Medium | 2D grid DP on a triangle, filled bottom-up | `O(n^2)` time, `O(n)` space | [C++](leetcode/triangle/triangle.cpp) | ✅ [C++](leetcode/triangle/my-solution.cpp) |
| 46 | [Ugly Number III](leetcode/ugly-number-iii/) | LeetCode | Medium |   |   |   | ✅ [C++](leetcode/ugly-number-iii/my-solution.cpp) |
| 47 | [Unique Paths](leetcode/unique-paths/) | LeetCode | Medium | Grid DP for counting paths, which collapses to a binomial coefficient | `O(min(m, n))` time, `O(1)` space | [C++](leetcode/unique-paths/unique-paths.cpp) | ✅ [C++](leetcode/unique-paths/my-solution.cpp) |
| 48 | [Unique Paths II](leetcode/unique-paths-ii/) | LeetCode | Medium | 2D grid DP (counting paths) | `O(m·n)` time, `O(n)` space | [C++](leetcode/unique-paths-ii/unique-paths-ii.cpp) |   |
| 49 | [Word Search](leetcode/word-search/) | LeetCode | Medium |   |   |   | ✅ [C++](leetcode/word-search/my-solution.cpp) |
| 50 | [Zigzag Conversion](leetcode/zigzag-conversion/) | LeetCode | Medium | Simulation, then periodic index arithmetic | `O(n)` time, `O(1) besides the output` space | [C++](leetcode/zigzag-conversion/zigzag-conversion.cpp) |   |

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
