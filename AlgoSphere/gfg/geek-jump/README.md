# Frog Jump

**GeeksforGeeks** · **Medium** · [Open the problem](https://www.geeksforgeeks.org/problems/geek-jump/1) · ✅ Solved in C++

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

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
