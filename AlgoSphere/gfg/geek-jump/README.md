# Frog Jump

**GeeksforGeeks** · **Medium** · [Open the problem](https://www.geeksforgeeks.org/problems/geek-jump/1) · ✅ Solved in C++

**Contents:** [Problem](#problem) · [Hints](#hints) · [My solution](#my-solution) · [Test cases](#test-cases)

## Problem

<details>
<summary>Problem statement</summary>

```text
Given an integer array height[] where height[i] represents the height of the i-th stair, a frog starts from the first stair and wants to reach the last stair.

From any stair i, the frog has two options: it can either jump to the (i+1)th stair or the (i+2)th stair. The cost of a jump is the absolute difference in height between the two stairs.

Determine the minimum total cost required for the frog to reach the last stair.

Example:

Input: heights[] = [20, 30, 40, 20]
Output: 20
Explanation: Minimum cost is incurred when the frog jumps from stair 0 to 1 then 1 to 3:
jump from stair 0 to 1: cost = |30 - 20| = 10
jump from stair 1 to 3: cost = |20 - 30| = 10
Total Cost = 10 + 10 = 20

Input: heights[] = [30, 20, 50, 10, 40]
Output: 30
Explanation: Minimum cost will be incurred when frog jumps from stair 0 to 2 then 2 to 4:
jump from stair 0 to 2: cost = |50 - 30| = 20
jump from stair 2 to 4: cost = |40 - 50| = 10
Total Cost = 20 + 10 = 30

Constraints:
1 ≤ height.size() ≤ 10^5
0 ≤ height[i] ≤ 10^4
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

The frog walks from the first stair to the last, moving forward one or two stairs at a time, and each move costs the height difference between where it lands and where it took off. Among all possible routes, you want the one whose total cost is smallest.

</details>

<details>
<summary>Hint 2 · Observation</summary>

Every stair (other than the first two) can only be reached from exactly one of two places: the stair just before it or the stair two before it. In the second example, stair 4 is reached either from stair 3 or from stair 2, and the cheaper total wins.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

With up to `10^5` stairs, trying every route is hopeless: the number of routes grows like the Fibonacci numbers, which is exponential. You need roughly one pass over the array, so aim for `O(n)` time.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

This is one-dimensional dynamic programming, the same shape as the climbing-stairs problem but minimizing cost instead of counting ways. It fits because the best cost to reach a stair depends only on the best costs to reach the stairs that lead into it.

</details>

<details>
<summary>Hint 5 · Key insight</summary>

The cheapest way to reach stair `i` is the smaller of two options: the best cost to reach `i-1` plus `|height[i] - height[i-1]|`, or the best cost to reach `i-2` plus `|height[i] - height[i-2]|`. How you got to those earlier stairs does not matter, only their best costs.

</details>

<details>
<summary>Hint 6 · What to track</summary>

Let `dp[i]` mean the minimum total cost to stand on stair `i`, with `dp[0] = 0`. Each value needs only the previous two, so you can keep just two numbers: the best cost one stair back and the best cost two stairs back.

</details>

<details>
<summary>Hint 7 · Approach</summary>

Set the cost for stair 0 to 0.
If there is a second stair, its cost is `|height[1] - height[0]|`.
For each stair `i` from 2 onward, compute the one-step option from `i-1` and the two-step option from `i-2`.
Take the smaller of the two as the cost for stair `i`.
Shift your two remembered values forward by one stair.
Return the cost stored for the last stair.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

The tricky part is getting the base cases right: stair 1 can only be reached from stair 0, so do not look at index `-1`. If there is only one stair the answer is 0, and with two stairs it is just their height difference. Totals stay below about `10^9`, so ordinary integers are enough. The algorithm runs in `O(n)` time and uses `O(1)` extra space with two variables, or `O(n)` if you keep the full array.

</details>

## My solution

| Language | Runtime | Memory | Tests passed | Attempts | Hints used | Accepted on |
| --- | --- | --- | --- | --- | --- | --- |
| C++ |   |   |   | 1 | 0 of 8 | 2026-11-30 |

```cpp
class Solution {
  public:
    int func(int i, vector<int>& height)
    {
        int n=height.size()-1;
        if(i==n)
        {
            return 0;
        }
        int o = abs(height[i]-height[i+1]) + func(i+1,height);
        int t = i<=n-2?abs(height[i]-height[i+2]) + func(i+2,height):INT_MAX;
        return min(o,t);
    }
    int minCost(vector<int>& height) {
        // Code here
        int n = height.size();
        vector<int> dp(n,0);
        dp[1] = abs(height[0] - height[1]);
        for(int i=2;i<n;i++)
        {
            int o = abs(height[i]-height[i-1]) + dp[i-1];
            int t = abs(height[i]-height[i-2]) + dp[i-2];
            dp[i] = min(o,t);
        }
        return dp[n-1];
    }
};
```

## Test cases

**Normal cases**

| Input | Expected | What it checks |
| --- | --- | --- |
| height = [10,20,30,10] | 20 | Mix of single and double jumps. |
| height = [5,1,7,3,9,4] | 7 | Zigzag heights favor alternating jump types. |
| height = [1,100,1,100,1] | 0 | Double jumps skip all peaks. |
| height = [10,40,20] | 10 | Direct double jump beats two single jumps. |
| height = [7,4,4,2,6,6,3,4] | 7 | Longer array with ties in choices. |

**Edge cases**

| Case | Input | Expected | Why it matters |
| --- | --- | --- | --- |
| Single element | height = [42] | 0 | Frog already at last stair. |
| Two elements max difference | height = [0,10000] | 10000 | Only one jump possible. |
| All equal | height = [5,5,5,5] | 0 | Every jump costs zero. |
| Sorted ascending | height = [1,2,3,4,5] | 4 | Cost equals total rise. |
| Extreme values | height = [0,10000,0,10000,0,10000] | 10000 | Alternating min and max heights. |
| Reverse sorted | height = [9,7,5,3] | 6 | Cost equals total drop. |

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
