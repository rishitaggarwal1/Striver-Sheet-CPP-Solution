# 0 - 1 Knapsack Problem

**GeeksforGeeks** · **Medium** · [Open the problem](https://www.geeksforgeeks.org/problems/0-1-knapsack-problem0945/1)

## Problem

<details>
<summary>Problem statement</summary>

```text
Given two arrays, val[] and wt[], where each element represents the value and weight of an item respectively, and an integer W representing the maximum capacity of the knapsack (the total weight it can hold).

Put the items into the knapsack such that the total value obtained is maximum without exceeding the capacity W.

Note: You can either include an item completely or exclude it entirely — fractional selection of items is not allowed. Each item is available only once.

Examples :

Input: W = 4, val[] = [1, 2, 3], wt[] = [4, 5, 1]
Output: 3
Explanation: Choose the last item, which weighs 1 unit and has a value of 3.

Input: W = 3, val[] = [1, 2, 3], wt[] = [4, 5, 6]
Output: 0
Explanation: Every item has a weight exceeding the knapsack's capacity (3).

Input: W = 5, val[] = [10, 40, 30, 50], wt[] = [5, 4, 2, 3]
Output: 80
Explanation: Choose the third item (value 30, weight 2) and the last item (value 50, weight 3) for a total value of 80.
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

You have a set of items, each with a weight and a value, and a bag that can hold at most `W` total weight. Pick a subset of items (each used at most once, never split) so that the total weight fits and the total value is as large as possible.

</details>

<details>
<summary>Hint 2 · Observation</summary>

Greedy choices fail: in the third example, taking the highest-value item (50, weight 3) and then the best remaining fit works, but in general picking by value or by value-per-weight can miss the best combination. Each item gives a simple yes/no decision, and what matters for later decisions is only how much capacity is left.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

Typical constraints have `n` up to about 1000 and `W` up to about 1000. Trying all `2^n` subsets is hopeless, but something around `O(n * W)` (about a million operations) is very comfortable.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

This is classic dynamic programming over items and remaining capacity, the take-or-skip DP on subsets. It fits because the best answer for the first `i` items with capacity `c` depends only on smaller subproblems: fewer items, and the same or smaller capacity.

</details>

<details>
<summary>Hint 5 · Key insight</summary>

For item `i` and capacity `c`, the best value is the larger of two options: skip the item (best using the previous items with capacity `c`), or take it if `wt[i] <= c` (`val[i]` plus the best using the previous items with capacity `c - wt[i]`).

</details>

<details>
<summary>Hint 6 · What to track</summary>

Keep an array `dp` of size `W + 1`, where `dp[c]` is the maximum value achievable with total weight at most `c` using the items processed so far. Start with every entry at 0, since no items means value 0.

</details>

<details>
<summary>Hint 7 · Approach</summary>

Create `dp[0..W]` filled with zeros.
For each item `i` in order:
  Loop `c` from `W` down to `wt[i]`.
  Set `dp[c]` to the max of `dp[c]` and `val[i] + dp[c - wt[i]]`.
After all items are processed, return `dp[W]`.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

The trickiest step is iterating capacity downward: going upward would let one item be counted twice, which turns this into unbounded knapsack. Edge cases: items heavier than `W` are skipped automatically by the loop bound, and if nothing fits the answer stays 0 (second example). If `W` is 0, the answer is 0. Time is `O(n * W)` and space is `O(W)`; a full 2D table would use `O(n * W)` space.

</details>

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
