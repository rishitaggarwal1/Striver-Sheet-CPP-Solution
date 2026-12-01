# Partition Into 2 Subsets with Min Sum Diff

**GeeksforGeeks** · **Hard** · [Open the problem](https://www.geeksforgeeks.org/problems/minimum-sum-partition3317/1) · ✅ Solved in C++ · 1.83 s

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

## My solution

| Language | Runtime | Memory | Tests passed | Attempts | Hints used | Accepted on |
| --- | --- | --- | --- | --- | --- | --- |
| C++ | 1.83 s |   | 1111 / 1111 | 1 | 0 of 8 | 2026-12-01 |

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

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
