# Partition Into 2 Subsets with Min Sum Diff

**GeeksforGeeks** · **Hard** · [Open the problem](https://www.geeksforgeeks.org/problems/minimum-sum-partition3317/1) · ✅ Solved in C++ · 0.8 s

**Contents:** [Problem](#problem) · [Hints](#hints) · [My solution](#my-solution) · [Test cases](#test-cases)

## Problem

<details>
<summary>Problem statement</summary>

```text
Given an array arr[]  containing non-negative integers, divide it into two sets set1 and set2 such that the absolute difference between their sums is minimum and find the minimum difference.

Examples:

Input: arr[] = [1, 6, 11, 5]
Output: 1
Explanation:
Subset1 = [1, 5, 6], sum of Subset1 = 12
Subset2 = [11], sum of Subset2 = 11
Hence, minimum difference is 1.

Input: arr[] = [1, 4]
Output: 3
Explanation:
Subset1 = [1], sum of Subset1 = 1
Subset2 = [4], sum of Subset2 = 4
Hence, minimum difference is 3.

Input: arr[] = [1]
Output: 1
Explanation:
Subset1 = [1], sum of Subset1 = 1
Subset2 = [], sum of Subset2 = 0
Hence, minimum difference is 1.

Constraints:
1 ≤ arr.size()*|sum of array elements| ≤ 10^5
1 ≤ arr[i] ≤ 10^5
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

You must give every element to one of two groups so that the two group totals are as close to each other as possible, and report how far apart they end up.

</details>

<details>
<summary>Hint 2 · Observation</summary>

Once you fix the sum `s` of one group, the other group's sum is forced to be `total - s`, so the difference is `|total - 2s|`. The whole question becomes which sums `s` are actually achievable by some subset.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

Trying all `2^n` assignments is hopeless for large `n`, but the constraint bounds `n * total` by `10^5`. That strongly hints at an `O(n * total)` method whose work scales with the number of possible sums rather than the number of subsets.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

This is a 0/1 knapsack style DP on subsets, the same family as Subset Sum. Each element is either taken or not, and the state is the sum reached so far.

</details>

<details>
<summary>Hint 5 · Key insight</summary>

You only need to know, for each value `s` from 0 to `total/2`, whether some subset sums to exactly `s`. The best answer is `total - 2s` for the largest reachable `s` that does not exceed `total/2`.

</details>

<details>
<summary>Hint 6 · What to track</summary>

Keep a boolean array `reach` of size `total/2 + 1`, where `reach[s]` is true if some subset of the elements processed so far sums to `s`. Start with only `reach[0]` true, since the empty subset gives sum 0.

</details>

<details>
<summary>Hint 7 · Approach</summary>

Compute `total`, the sum of all elements, and let `half = total / 2` using integer division.
Set `reach[0]` to true and every other entry to false.
For each element `x`, loop `s` downward from `half` to `x` and set `reach[s]` to true if `reach[s - x]` is true.
After all elements are processed, scan `s` downward from `half` and stop at the first true `reach[s]`.
Return `total - 2s`.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

The trickiest step is iterating `s` downward, because going upward would let one element be counted twice in the same round. Edge cases: with a single element the answer is that element itself, and since one group may be empty, `reach[0]` is always a valid fallback. Time is `O(n * total)` and space is `O(total)` thanks to the 1D array.

</details>

## My solution

| Language | Runtime | Memory | Tests passed | Attempts | Hints used | Accepted on |
| --- | --- | --- | --- | --- | --- | --- |
| C++ | 0.8 s |   | 1111 / 1111 | 2 | 0 of 8 | 2026-12-01 |

```cpp
class Solution {
  public:
    int minDifference(vector<int>& arr) {
        // code here
        int n = arr.size();
        int sum = 0;
        for(int i=0;i<n;i++)
        {
            sum+=arr[i];
        }
        int su=sum;
        sum=(sum/2);
        vector<vector<bool>> v(n+1,vector<bool>(sum+1,false));
        for(int i=0;i<=n;i++)
        {
            v[i][0]=true;
        }
        for(int i=1;i<=n;i++)
        {
            for(int j=1;j<=sum;j++)
            {
                if(arr[i-1]<=j)
                {
                    v[i][j]=(v[i-1][j] || v[i-1][j-arr[i-1]]);
                }
                else
                {
                    v[i][j]=v[i-1][j];
                }
            }
        }
        for(int i=sum;i>=0;i--)
        {
            if(v[n][i]==true)
            {
                return (su-2*i);
            }
        }
    }
};
```

<details>
<summary>Earlier accepted versions (1)</summary>

**C++ · 2026-12-01 · 1.83 s**

```cpp
class Solution {
  public:
    int minDifference(vector<int>& arr) {
        // code here
        int n = arr.size();
        int sum = 0;
        for(int i=0;i<n;i++)
        {
            sum+=arr[i];
        }
        vector<vector<bool>> v(n+1,vector<bool>(sum+1,false));
        for(int i=0;i<=n;i++)
        {
            v[i][0]=true;
        }
        for(int i=1;i<=n;i++)
        {
            for(int j=1;j<=sum;j++)
            {
                if(arr[i-1]<=j)
                {
                    v[i][j]=(v[i-1][j] || v[i-1][j-arr[i-1]]);
                }
                else
                {
                    v[i][j]=v[i-1][j];
                }
            }
        }
        for(int i=sum/2;i>=0;i--)
        {
            if(v[n][i]==true)
            {
                return (sum-2*i);
            }
        }
    }
};
```

</details>

## Test cases

**Normal cases**

| Input | Expected | What it checks |
| --- | --- | --- |
| arr = [3,1,4,2,2] | 0 | Total 12 splits evenly into 6 and 6. |
| arr = [1,2,7] | 4 | Best split is [7] vs [1,2], giving 7-3=4. |
| arr = [5,10,15,20,25] | 5 | Total 75, best subset sum is 35, so 40-35=5. |
| arr = [8,6,5] | 3 | Best split is [8] vs [6,5], giving 11-8=3. |
| arr = [2,3,7,8,10] | 0 | Total 30, and [7,8] equals [2,3,10] at 15 each. |

**Edge cases**

| Case | Input | Expected | Why it matters |
| --- | --- | --- | --- |
| Single max element | arr = [100000] | 100000 | One set is empty, so the difference is the element itself. |
| Two equal elements | arr = [5,5] | 0 | They split perfectly. |
| All equal, odd count | arr = [7,7,7] | 7 | One set has an extra 7. |
| All ones, even count | arr = [1,1,1,1,1,1,1,1,1,1] | 0 | Five ones on each side. |
| One dominant element | arr = [1,2,3,100] | 94 | 100 vs 6. |
| Powers of two | arr = [1,2,4,8,16] | 1 | Total 31 is odd, so 16 vs 15 is the best. |

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
