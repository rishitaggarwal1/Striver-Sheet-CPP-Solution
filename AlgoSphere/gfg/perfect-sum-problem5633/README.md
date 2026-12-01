# Count Subsets with Sum

**GeeksforGeeks** · **Medium** · [Open the problem](https://www.geeksforgeeks.org/problems/perfect-sum-problem5633/1)

## Problem

<details>
<summary>Problem statement</summary>

```text
Given an array arr[] of non-negative integers and an integer target, count all subsets of the array whose sum is equal to the given target.

Examples:

Input: arr[] = [5, 2, 3, 10, 6, 8], target = 10
Output: 3
Explanation: The subsets {5, 2, 3}, {2, 8}, and {10} sum up to the target 10.

Input: arr[] = [2, 5, 1, 4, 3], target = 10
Output: 3
Explanation: The subsets {2, 1, 4, 3}, {5, 1, 4}, and {2, 5, 3} sum up to the target 10.

Input: arr[] = [5, 7, 8], target = 3
Output: 0
Explanation: There are no subsets of the array that sum up to the target 3.

Input: arr[] = [35, 2, 8, 22], target = 0
Output: 1
Explanation: The empty subset is the only subset with a sum of 0.
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

You need to count how many different ways you can pick some elements (each element at most once, possibly none) so that the picked elements add up exactly to `target`. Subsets are told apart by which positions you pick, not by their values.

</details>

<details>
<summary>Hint 2 · Observation</summary>

Look at the last example: the empty subset counts, so a target of 0 always has at least one way. Also, if the array contains zeros, each zero can be taken or left without changing the sum, which multiplies the number of ways.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

Trying every subset means `2^n` choices, which blows up past roughly 25 elements. Since the sums you care about only range from 0 to `target`, aim for something like `O(n * target)`.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

This is the counting version of 0/1 knapsack, also known as DP on subsets or subsequences. It fits because each element is a binary choice, take it or skip it, and the only thing that matters afterwards is the running sum.

</details>

<details>
<summary>Hint 5 · Key insight</summary>

The number of ways to reach sum `s` using the first `i` elements equals the ways to reach `s` without element `i`, plus the ways to reach `s - arr[i]` with the earlier elements, when `s >= arr[i]`. Overlapping states collapse into one count per (prefix, sum) pair.

</details>

<details>
<summary>Hint 6 · What to track</summary>

Keep a 1D array `ways` of size `target + 1`, where `ways[s]` is the number of subsets of the elements processed so far that sum to exactly `s`. Initialize `ways[0] = 1` for the empty subset and every other entry to 0.

</details>

<details>
<summary>Hint 7 · Approach</summary>

Create `ways` with `target + 1` entries, all 0, then set `ways[0] = 1`.
For each element `x` in the array:
  Go through `s` from `target` down to `x`, including `x`.
  Add `ways[s - x]` to `ways[s]`.
When every element is processed, return `ways[target]`.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

Iterate `s` downward so each element is used at most once. Going upward would reuse `x` within the same pass and count invalid subsets. Zeros are handled correctly: for `x = 0`, the update doubles each entry, which is right because each zero can be taken or left. Elements larger than `target` change nothing. Take results modulo a given value if the problem asks for one. Time is `O(n * target)` and space is `O(target)`.

</details>

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
