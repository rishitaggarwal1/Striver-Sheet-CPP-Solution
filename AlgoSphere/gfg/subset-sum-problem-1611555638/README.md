# Subset Sum Problem

**GeeksforGeeks** · **Medium** · [Open the problem](https://www.geeksforgeeks.org/problems/subset-sum-problem-1611555638/1)

**Contents:** [Problem](#problem) · [Hints](#hints) · [Test cases](#test-cases)

## Problem

<details>
<summary>Problem statement</summary>

```text
Given an array of positive integers arr[] and a value sum, find if there is a subset of arr[] with sum equal to given sum.

Examples:

Input: arr[] = [3, 34, 4, 12, 5, 2], sum = 9
Output: true
Explanation: Here there exists a subset with target sum = 9, 4+3+2 = 9.

Input: arr[] = [3, 34, 4, 12, 5, 2], sum = 30
Output: false
Explanation: There is no subset with target sum 30.

Input: arr[] = [1, 2, 3], sum = 6
Output: true
Explanation: The entire array can be taken as a subset, giving 1 + 2 + 3 = 6.
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

You may pick any collection of the numbers, each used at most once and in any order. Is there some choice whose total is exactly `sum`? You only need a yes or no answer, not the subset itself.

</details>

<details>
<summary>Hint 2 · Observation</summary>

Each element is either taken or not taken, and since all values are positive, any element larger than the remaining target can never be used. In the first example 34 and 12 are useless for target 9, and many different choices can lead to the same partial total.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

Typical constraints are about `n <= 200` and `sum <= 10^4`, so trying all `2^n` subsets is hopelessly slow. A bound like `O(n * sum)` (about 2 million operations) is the target, which means the target value itself should be part of the state.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

This is the classic 0/1 knapsack pattern, dynamic programming over a prefix of the items and a reachable total. It fits because the take-or-skip choices create overlapping subproblems: different subsets of a prefix can reach the same total.

</details>

<details>
<summary>Hint 5 · Key insight</summary>

Whether total `t` is reachable using the first `i` items depends only on two cases. Either `t` was already reachable with the first `i-1` items (skip item `i`), or `t - arr[i]` was reachable with them (take item `i`).

</details>

<details>
<summary>Hint 6 · What to track</summary>

Keep a boolean array `dp` of size `sum + 1`, where `dp[t]` means some subset of the items processed so far adds up to exactly `t`. Start with `dp[0] = true`, because the empty subset makes 0, and every other entry false.

</details>

<details>
<summary>Hint 7 · Approach</summary>

Create `dp` of length `sum + 1` with only `dp[0]` set to true.
For each number `x` in the array:
  Loop `t` from `sum` down to `x`.
  If `dp[t - x]` is true, set `dp[t]` to true.
After all items are processed, return `dp[sum]`.
Optionally stop early as soon as `dp[sum]` becomes true.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

The trickiest step is iterating `t` downward. Going upward would let the same item be reused within one pass, which turns this into the unbounded version. Elements larger than `sum` are skipped naturally by the loop bounds, and `sum = 0` is true via the empty subset. Time is `O(n * sum)` and space is `O(sum)`, or `O(n * sum)` if you keep the full 2D table.

</details>

## Test cases

**Normal cases**

| Input | Expected | What it checks |
| --- | --- | --- |
| arr = [2, 3, 7, 8, 10]<br>sum = 11 | true | 3+8=11 exists. |
| arr = [1, 5, 11, 5]<br>sum = 22 | true | Whole array sums to the target. |
| arr = [4, 8, 12, 16]<br>sum = 10 | false | All elements are multiples of 4, so 10 cannot be formed. |
| arr = [6, 2, 9, 14, 3]<br>sum = 20 | true | 6+14=20 exists. |
| arr = [5, 10, 15, 20]<br>sum = 35 | true | 15+20=35 exists. |

**Edge cases**

| Case | Input | Expected | Why it matters |
| --- | --- | --- | --- |
| Single element | arr = [7]<br>sum = 7 | true | Equals the target. |
| Single element | arr = [7]<br>sum = 3 | false | Cannot form a smaller target. |
| Exceeds total | arr = [1, 2, 3]<br>sum = 7 | false | The target is larger than the sum of all elements. |
| All-equal duplicates | arr = [3, 3, 3, 3]<br>sum = 9 | true | Three copies of 3 are used. |
| Minimum target | arr = [1, 1, 1, 1]<br>sum = 1 | true | Sum 1 is formed by one element. |
| All too large | arr = [50, 60, 70]<br>sum = 20 | false | Every element exceeds the target. |

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
