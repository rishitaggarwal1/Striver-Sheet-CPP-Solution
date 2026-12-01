# Partition Equal Subset Sum

**LeetCode** · **Medium** · [Open the problem](https://leetcode.com/problems/partition-equal-subset-sum/)

## Problem

<details>
<summary>Problem statement</summary>

```text
Given an integer array nums, return true if you can partition the array into two subsets such that the sum of the elements in both subsets is equal or false otherwise.

Example 1:

Input: nums = [1,5,11,5]
Output: true
Explanation: The array can be partitioned as [1, 5, 5] and [11].

Example 2:

Input: nums = [1,2,3,5]
Output: false
Explanation: The array cannot be partitioned into equal sum subsets.

Constraints:

- 1 <= nums.length <= 200

- 1 <= nums[i] <= 100
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

You need to decide whether some group of the numbers adds up to exactly half of the total sum. If one group hits half, the leftover numbers automatically make up the other half.

</details>

<details>
<summary>Hint 2 · Observation</summary>

In Example 2 the total is 11, which is odd, so no equal split can exist. In Example 1 the total is 22, and you only need to find numbers summing to 11, which `[11]` alone does.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

Trying every subset costs `2^200`, which is far too slow. But the values are small: the total is at most `200 * 100 = 20000`, so the target is at most 10000. An approach costing about `n * target`, roughly 2 million steps, is fast enough.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

This is the 0/1 knapsack pattern, also called subset-sum DP. Each element is either taken once or skipped, and the question is whether a particular sum can be reached.

</details>

<details>
<summary>Hint 5 · Key insight</summary>

Instead of tracking which subsets you chose, track which sums are reachable. When you process a new number `x`, any sum `s` that was already reachable makes `s + x` reachable too.

</details>

<details>
<summary>Hint 6 · What to track</summary>

Keep a boolean array `reachable` with indices `0..target`, where `reachable[s]` means some subset of the numbers processed so far sums to exactly `s`. Start with only `reachable[0]` set to true, because the empty subset sums to zero.

</details>

<details>
<summary>Hint 7 · Approach</summary>

Compute the total; if it is odd, return false.
Set `target = total / 2` and create `reachable` with only index 0 true.
For each number `x` in nums:
  for `s` going downward from `target` to `x`, set `reachable[s]` to true if `reachable[s - x]` is true.
  Optionally stop early once `reachable[target]` becomes true.
Return `reachable[target]`.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

The trickiest step is iterating `s` downward. Going upward would let the same `x` be counted more than once in a single pass. Edge cases: an odd total returns false immediately, a single element always returns false, and any element larger than `target` makes the answer false. Time is `O(n * target)` and space is `O(target)`.

</details>

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
