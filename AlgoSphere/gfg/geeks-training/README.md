# Geek's Training

**GeeksforGeeks** · **Medium** · [Open the problem](https://www.geeksforgeeks.org/problems/geeks-training/1) · ✅ Solved in C++ · 0.87 s

**Contents:** [Problem](#problem) · [Hints](#hints) · [My solution](#my-solution) · [Test cases](#test-cases)

## Problem

<details>
<summary>Problem statement</summary>

```text
Geek is attending a training program for n days. Each day he must perform exactly one of three activities: Running, Fighting, or Learning. Each activity earns a certain number of merit points, which can differ from day to day.
To improve all his skills, Geek cannot perform the same activity on two consecutive days.
Given a 2D matrix mat[][], where for the i-th day:

- mat[i][0] is the merit points for Running

- mat[i][1] is the merit points for Fighting

- mat[i][2] is the merit points for Learning

Return the maximum total merit points Geek can earn over the n days.

Example:

Input: mat[][] = [[8, 7, 1], [9, 2, 1]]
Output: 16
Explanation: Picking the best activity on day 1 (Running, 8) blocks Running on day 2,
so the best he could then get is Fighting (2), giving 10.
Instead, Geek does Fighting on day 1 (7) and Running on day 2 (9), giving 7 + 9 = 16.

Input: mat[][] = [[2, 5, 3], [6, 4, 1], [3, 7, 2], [4, 4, 9]]
Output: 27
Explanation: One optimal plan is Fighting (5), Running (6), Fighting (7), Learning (9).
No activity repeats on consecutive days, and the total is 5 + 6 + 7 + 9 = 27.

Input: mat[][]= [[4, 2, 6]]
Output: 6
Explanation: With only one day there is no consecutive-day restriction, so Geek simply picks the best activity, Learning, and earns 6 points.
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

You must pick one of three columns in every row of the matrix so that no two adjacent rows use the same column, and you want the sum of the picked values to be as large as possible.

</details>

<details>
<summary>Hint 2 · Observation</summary>

Greedily taking the largest value each day can fail, as the first example shows: taking 8 on day 1 forces a poor choice on day 2. What a day's choice costs you depends only on which activity was done the day before, not on anything earlier.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

`n` can be up to about `10^5`, so trying all `3 * 2^(n-1)` valid schedules is impossible. With only three activities per day, a solution that does constant work per day, `O(n)` overall, is the target.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

This is dynamic programming over days with a small state: the activity chosen on the current day. It fits because the best future depends only on the last activity, so overlapping subproblems collapse into a few values per day.

</details>

<details>
<summary>Hint 5 · Key insight</summary>

Let `best[i][j]` be the maximum total for days `0..i` given that day `i` uses activity `j`. Then `best[i][j] = mat[i][j] + max(best[i-1][k])` over the two activities `k` that differ from `j`.

</details>

<details>
<summary>Hint 6 · What to track</summary>

You only need three numbers from the previous day: the best total ending in Running, ending in Fighting, and ending in Learning. Each day you compute three new numbers from those three and then replace the old ones.

</details>

<details>
<summary>Hint 7 · Approach</summary>

Set the three running totals to `mat[0][0]`, `mat[0][1]`, `mat[0][2]`.
For each later day `i`, compute new Running = `mat[i][0]` + max(prev Fighting, prev Learning).
Compute new Fighting = `mat[i][1]` + max(prev Running, prev Learning).
Compute new Learning = `mat[i][2]` + max(prev Running, prev Fighting).
Compute all three new values from the old ones before overwriting any of them.
After the last day, return the maximum of the three totals.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

The trickiest step is the update: if you overwrite one value before computing the others, later updates read a mixed state, so use temporary values. Edge cases: with `n = 1` the answer is just the row maximum, and rows where several activities tie need no special handling. Time is `O(n)` and extra space is `O(1)`, or `O(n)` if you keep the full table.

</details>

## My solution

| Language | Runtime | Memory | Tests passed | Attempts | Hints used | Accepted on |
| --- | --- | --- | --- | --- | --- | --- |
| C++ | 0.87 s |   | 1115 / 1115 | 1 | 0 of 8 | 2026-12-03 |

```cpp
class Solution {
  public:
    int func(vector<vector<int>>& mat, int i, int j, vector<vector<int>>& dp)
    {
        if(i==mat.size())
            return 0;
        int x=-1,y=-1,z=-1;
        if(dp[i][j]!=-1)    return dp[i][j];
        if(j==-1)
        {
            x = mat[i][0] + func(mat,i+1,0,dp);
            y = mat[i][1] + func(mat,i+1,1,dp);
            z = mat[i][2] + func(mat,i+1,2,dp);
        }
        else if(j==0)
        {
            y = mat[i][1] + func(mat,i+1,1,dp);
            z = mat[i][2] + func(mat,i+1,2,dp);
        }
        else if(j==1)
        {
            x = mat[i][0] + func(mat,i+1,0,dp);
            z = mat[i][2] + func(mat,i+1,2,dp);
        }
        else
        {
            x = mat[i][0] + func(mat,i+1,0,dp);
            y = mat[i][1] + func(mat,i+1,1,dp);
        }
        x = max(x,y);
        x=max(x,z);
        return dp[i][j]=x;
    }
    int maximumPoints(vector<vector<int>>& mat) {
        // code here
        int n = mat.size();
        vector<vector<int>> v(n+1,vector<int>(3));
        v[0][0] = mat[0][0];
        v[0][1] = mat[0][1];
        v[0][2] = mat[0][2];
        for(int i=1;i<n;i++)
        {
            v[i][0] = mat[i][0] + max(v[i-1][1],v[i-1][2]);
            v[i][1] = mat[i][1] + max(v[i-1][0],v[i-1][2]);
            v[i][2] = mat[i][2] + max(v[i-1][0],v[i-1][1]);
        }
        int m = max(v[n-1][0],v[n-1][1]);
        m = max(m,v[n-1][2]);
        return m;
    }
};
```

## Test cases

**Normal cases**

| Input | Expected | What it checks |
| --- | --- | --- |
| mat = [[1,2,5],[3,1,1],[3,3,3]] | 11 | Small 3-day case where the greedy best on day 1 still fits an optimal plan. |
| mat = [[10,40,70],[20,50,80],[30,60,90]] | 210 | Increasing values; the optimum alternates Learning with other activities. |
| mat = [[5,1,1],[5,1,1],[5,1,1],[5,1,1]] | 12 | Running dominates every day but cannot be taken on consecutive days. |
| mat = [[3,9,4],[8,2,7],[1,6,5]] | 23 | Mixed values requiring the DP to compare non-greedy choices. |
| mat = [[7,3,2],[1,8,4],[6,2,9],[3,5,1],[4,4,8]] | 37 | Five-day case with a varied optimal path. |

**Edge cases**

| Case | Input | Expected | Why it matters |
| --- | --- | --- | --- |
| Single day all zeros | mat = [[0,0,0]] | 0 | Minimum values. |
| All equal | mat = [[7,7,7],[7,7,7],[7,7,7]] | 21 | Any alternating plan works. |
| Dominant column | mat = [[1,100,1],[1,100,1],[1,100,1]] | 201 | The big value can only be taken on alternate days. |
| Single day ties | mat = [[5,5,5]] | 5 | One day with equal points. |
| Two days same best | mat = [[10,1,1],[10,1,1]] | 11 | Greedy repetition is forbidden. |

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
