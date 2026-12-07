# Minimum Number of Food Buckets to Feed the Hamsters

**LeetCode** · **Medium** · [Open the problem](https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/) · ✅ Solved in C++

**Contents:** [Problem](#problem) · [Hints](#hints) · [My solution](#my-solution) · [Test cases](#test-cases)

## Problem

<details>
<summary>Problem statement</summary>

```text
You are given a 0-indexed string hamsters where hamsters[i] is either:

- 'H' indicating that there is a hamster at index i, or

- '.' indicating that index i is empty.

You will add some number of food buckets at the empty indices in order to feed the hamsters. A hamster can be fed if there is at least one food bucket to its left or to its right. More formally, a hamster at index i can be fed if you place a food bucket at index i - 1 and/or at index i + 1.

Return the minimum number of food buckets you should place at empty indices to feed all the hamsters or -1 if it is impossible to feed all of them.

Example 1:

Input: hamsters = "H..H"
Output: 2
Explanation: We place two food buckets at indices 1 and 2.
It can be shown that if we place only one food bucket, one of the hamsters will not be fed.

Example 2:

Input: hamsters = ".H.H."
Output: 1
Explanation: We place one food bucket at index 2.

Example 3:

Input: hamsters = ".HHH."
Output: -1
Explanation: If we place a food bucket at every empty index as shown, the hamster at index 2 will not be able to eat.

Constraints:

- 1 <= hamsters.length <= 10^5

- hamsters[i] is either'H' or '.'.
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

Each hamster needs an empty cell holding food directly next to it, on its left or its right. Choose as few such cells as possible, or report that some hamster can never be served.

</details>

<details>
<summary>Hint 2 · Observation</summary>

One bucket can serve two hamsters only when it sits in a gap between them, as in "H.H". A hamster whose neighbors are both hamsters or the string boundary can never be fed, which is what makes Example 3 impossible.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

With up to `10^5` characters, trying every subset of empty cells is exponential and far too slow. Aim for a single linear pass, `O(n)`.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

This is a greedy left-to-right scan. Scanning in order works because each decision only affects the next couple of positions, so a locally best choice never hurts later hamsters.

</details>

<details>
<summary>Hint 5 · Key insight</summary>

When you reach a hamster that is not already fed, prefer placing the bucket on its right if that cell is empty. A right-side bucket can also feed the next hamster two positions ahead. Use the left cell only when the right cell is unavailable.

</details>

<details>
<summary>Hint 6 · What to track</summary>

Track the running bucket count and an index pointer you can advance past cells already handled. Once a bucket goes at `i+1`, any hamster at `i+2` is fed, so you can skip to `i+3`. Alternatively, mark bucket positions in a copy of the string and check the left cell for an existing bucket first.

</details>

<details>
<summary>Hint 7 · Approach</summary>

Start at `i = 0` with count 0.
If `s[i]` is '.', move to `i+1`.
If `s[i]` is 'H' and `i+1` is in range and empty: count++, jump to `i+3`.
Else if `i-1 >= 0` and `s[i-1]` is empty: count++, move to `i+1`.
Otherwise return -1.
At the end, return count.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

The trickiest part is the left-side case. The jump to `i+3` after a right bucket guarantees you never place a left bucket where one was already needed, and a hamster that reaches the left check was not covered by an earlier right bucket. Edge cases: a single "H" returns -1, "HH" returns -1, an 'H' at either end has only one possible neighbor, and a string with no hamsters returns 0. Time is `O(n)` and extra space is `O(1)`.

</details>

## My solution

| Language | Runtime | Memory | Tests passed | Attempts | Hints used | Accepted on |
| --- | --- | --- | --- | --- | --- | --- |
| C++ |   |   |   | 1 | 0 of 8 | 2026-12-07 |

```cpp
class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.length();
        int ans = 0;
        if(n==1 && hamsters[0]=='H')    return -1;
        if(n==1 && hamsters[0]=='.')    return 0;
        for(int i=0;i<n;i++)
        {
            if(hamsters[i]=='H')
            {
                if((i==0 && hamsters[i+1]=='H') || (i==n-1 && hamsters[i-1]=='H'))
                    return -1;
                else if(hamsters[i+1]=='H' && hamsters[i-1]=='H')
                    return -1;
                if((i!=n-1 && hamsters[i+1]=='1') || (i!=0 && hamsters[i-1]=='1'))
                    continue;
                if(i!=n-1 && hamsters[i+1]=='.')
                {
                    hamsters[i+1]='1';
                    ans++;
                }
                else if(i!=0 && hamsters[i-1]=='.')
                {
                    hamsters[i-1]='1';
                    ans++;
                }
            }

        }
        
        return ans;
    }
};
```

## Test cases

**Normal cases**

| Input | Expected | What it checks |
| --- | --- | --- |
| hamsters = "H.H" | 1 | One bucket shared by two hamsters. |
| hamsters = ".H.H.H." | 2 | Greedy right placement shares a bucket. |
| hamsters = "H.HH." | 2 | Adjacent hamsters each need separate sides. |
| hamsters = "..H..H.." | 2 | Hamsters too far apart to share. |
| hamsters = ".HH.H.H." | 3 | Mix of left placement and shared buckets. |

**Edge cases**

| Case | Input | Expected | Why it matters |
| --- | --- | --- | --- |
| Single hamster | hamsters = "H" | -1 | No empty neighbor. |
| Single empty | hamsters = "." | 0 | No hamsters to feed. |
| All hamsters | hamsters = "HH" | -1 | Impossible. |
| No hamsters | hamsters = "....." | 0 | Zero buckets. |
| Hamster at end | hamsters = ".H" | 1 | Must use left bucket. |
| Boundary blocked | hamsters = "HHH." | -1 | First hamster has no empty neighbor. |

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
