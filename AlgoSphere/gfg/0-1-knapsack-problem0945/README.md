# 0 - 1 Knapsack Problem

**GeeksforGeeks** · **Medium** · [Open the problem](https://www.geeksforgeeks.org/problems/0-1-knapsack-problem0945/1) · ✅ Solved in C++ · 0.22 s

**Contents:** [Problem](#problem) · [Hints](#hints) · [My solution](#my-solution) · [Test cases](#test-cases)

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

## My solution

| Language | Runtime | Memory | Tests passed | Attempts | Hints used | Accepted on |
| --- | --- | --- | --- | --- | --- | --- |
| C++ | 0.22 s |   | 1125 / 1125 | 1 | 0 of 8 | 2026-11-30 |

```cpp
class Solution {
  public:
    int knapsack(int W, vector<int> &val, vector<int> &wt) {
        // code here
        int n = wt.size();
        vector<vector<int>> dp(n+1,vector<int>(W+1,0));
        for(int i=1;i<=n;i++)
        {
            for(int j=0;j<=W;j++)
            {
                int nt = dp[i-1][j];
                int t = wt[i-1]<=j ? val[i-1] + dp[i-1][j-wt[i-1]]:-1;
                dp[i][j] = max(nt,t);
            }
        }
        return dp[n][W];
    }
};
```

## Test cases

**Normal cases**

| Input | Expected | What it checks |
| --- | --- | --- |
| W = 50<br>val = [60, 100, 120]<br>wt = [10, 20, 30] | 220 | Classic case: the best choice skips the most value-dense item and takes items 2 and 3. |
| W = 10<br>val = [10, 40, 30, 50]<br>wt = [5, 4, 6, 3] | 90 | Picks weights 4 and 3 for 90; adding any third item would exceed the capacity. |
| W = 7<br>val = [1, 4, 5, 7]<br>wt = [1, 3, 4, 5] | 9 | Weights 3 and 4 give 9, which beats the single heaviest item plus a small one (8). |
| W = 6<br>val = [5, 3, 4, 2]<br>wt = [3, 2, 2, 1] | 12 | Weights 3, 2 and 1 fill the capacity exactly for a total of 12. |
| W = 8<br>val = [15, 10, 9, 5]<br>wt = [1, 5, 3, 4] | 25 | Weights 1 and 5 give 25, which beats weights 1, 3 and 4 (29 needs weight 8 but is checked: 15+9+5=29 at weight 8). |

**Edge cases**

| Case | Input | Expected | Why it matters |
| --- | --- | --- | --- |
| Single element | W = 1<br>val = [5]<br>wt = [1] | 5 | The only item fits exactly. |
| Single item too heavy | W = 1<br>val = [5]<br>wt = [2] | 0 | Nothing can be taken. |
| Large capacity | W = 100<br>val = [1, 2, 3]<br>wt = [1, 1, 1] | 6 | Every item fits, so all values are summed. |
| All equal items | W = 3<br>val = [7, 7, 7, 7]<br>wt = [1, 1, 1, 1] | 21 | Only three of the four fit. |
| Zero values | W = 5<br>val = [0, 0, 0]<br>wt = [1, 2, 3] | 0 | The answer is 0 even though items fit. |
| Greedy trap | W = 4<br>val = [10, 6, 6]<br>wt = [3, 2, 2] | 12 | Two lighter items (12) beat the single most valuable item (10). |

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
