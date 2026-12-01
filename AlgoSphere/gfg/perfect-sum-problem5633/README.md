# Count Subsets with Sum

**GeeksforGeeks** · **Medium** · [Open the problem](https://www.geeksforgeeks.org/problems/perfect-sum-problem5633/1) · ✅ Solved in C++ · 0.02 s

**Contents:** [Problem](#problem) · [Hints](#hints) · [My solution](#my-solution) · [Test cases](#test-cases)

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

## My solution

| Language | Runtime | Memory | Tests passed | Attempts | Hints used | Accepted on |
| --- | --- | --- | --- | --- | --- | --- |
| C++ | 0.02 s |   | 1116 / 1116 | 1 | 0 of 8 | 2026-12-01 |

```cpp
class Solution {
  public:
    int ans = 0;
    void func(vector<int>& arr, int sum, int n, int t)
    {
        if(t==sum)
        {
            ans++;
            return;
        }
        if(n<0 || t>sum)
            return;
        func(arr,sum,n-1,t+arr[n]);
        func(arr,sum,n-1,t);
        return;
    }
    int perfectSum(vector<int>& arr, int sum) {
        // code here
        int n = arr.size();
        vector<vector<int>> v(n+1,vector<int>(sum+1,0));
        v[0][0]=1;
        for(int i=1;i<=n;i++)
        {
            for(int j=0;j<=sum;j++)
            {
                if(arr[i-1]<=j)
                {
                    v[i][j]=v[i-1][j] + v[i-1][j-arr[i-1]];
                }
                else
                {
                    v[i][j]=v[i-1][j];
                }
            }
        }
        return v[n][sum];
    }
};
```

## Test cases

**Normal cases**

| Input | Expected | What it checks |
| --- | --- | --- |
| arr = [1, 2, 3]<br>target = 3 | 2 | Subsets {3} and {1,2}. |
| arr = [1, 2, 3, 4, 5]<br>target = 5 | 3 | Subsets {5}, {1,4} and {2,3}. |
| arr = [3, 34, 4, 12, 5, 2]<br>target = 9 | 2 | Subsets {4,5} and {3,4,2}. |
| arr = [1, 1, 2, 3]<br>target = 4 | 3 | Duplicate values count as distinct subsets: {1a,3}, {1b,3} and {1,1,2}. |
| arr = [2, 4, 6, 10]<br>target = 16 | 2 | Subsets {6,10} and {2,4,10}. |

**Edge cases**

| Case | Input | Expected | Why it matters |
| --- | --- | --- | --- |
| Single element | arr = [5]<br>target = 5 | 1 | The element itself equals the target. |
| No valid answer | arr = [5]<br>target = 3 | 0 | The only element does not match the target. |
| Zeros | arr = [0, 0, 1]<br>target = 1 | 4 | Each zero doubles the count, giving 2^2 * 1. |
| All zeros | arr = [0, 0, 0]<br>target = 0 | 8 | Every one of the 2^3 subsets has sum 0. |
| All equal | arr = [2, 2, 2, 2]<br>target = 4 | 6 | Choose any 2 of the 4 elements, C(4,2) = 6. |
| Full set | arr = [1, 2, 3]<br>target = 6 | 1 | Only the whole array reaches the target. |
| Target exceeds total | arr = [1, 2]<br>target = 10 | 0 | The target is larger than the sum of all elements. |

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
