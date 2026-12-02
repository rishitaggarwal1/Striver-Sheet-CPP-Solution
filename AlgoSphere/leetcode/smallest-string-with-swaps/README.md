# Smallest String With Swaps

**LeetCode** · **Medium** · [Open the problem](https://leetcode.com/problems/smallest-string-with-swaps/) · ✅ Solved in C++

**Contents:** [Problem](#problem) · [Hints](#hints) · [My solution](#my-solution) · [Test cases](#test-cases)

## Problem

<details>
<summary>Problem statement</summary>

```text
You are given a string s, and an array of pairs of indices in the string pairs where pairs[i] = [a, b] indicates 2 indices(0-indexed) of the string.

You can swap the characters at any pair of indices in the given pairs any number of times.

Return the lexicographically smallest string that s can be changed to after using the swaps.

Example 1:

Input: s = "dcab", pairs = [[0,3],[1,2]]
Output: "bacd"
Explaination:
Swap s[0] and s[3], s = "bcad"
Swap s[1] and s[2], s = "bacd"

Example 2:

Input: s = "dcab", pairs = [[0,3],[1,2],[0,2]]
Output: "abcd"
Explaination:
Swap s[0] and s[3], s = "bcad"
Swap s[0] and s[2], s = "acbd"
Swap s[1] and s[2], s = "abcd"

Example 3:

Input: s = "cba", pairs = [[0,1],[1,2]]
Output: "abc"
Explaination:
Swap s[0] and s[1], s = "bca"
Swap s[1] and s[2], s = "bac"
Swap s[0] and s[1], s = "abc"

Constraints:

- 1 <= s.length <= 10^5

- 0 <= pairs.length <= 10^5

- 0 <= pairs[i][0], pairs[i][1] < s.length

- s only contains lower case English letters.
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

You may repeatedly exchange characters at certain allowed position pairs, as often as you like. The task is to find the alphabetically earliest string you can end up with.

</details>

<details>
<summary>Hint 2 · Observation</summary>

In Example 3, positions 0 and 1 are linked and 1 and 2 are linked, so position 0 can effectively trade with position 2 even though that pair was never given. Allowed swaps chain together, and within a linked group the characters seem freely rearrangeable.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

Both the string length and the number of pairs go up to `10^5`, so you need roughly `O(n log n)` time. Simulating swaps or searching over reachable strings explodes combinatorially, so you must reason about the structure of the pairs instead.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

Treat indices as nodes and pairs as edges, then find connected components. Union-Find (Disjoint Set Union) or BFS/DFS both work, because what matters is which indices end up mutually reachable.

</details>

<details>
<summary>Hint 5 · Key insight</summary>

Within one connected component, any permutation of its characters is achievable, since adjacent swaps along a connected graph generate every permutation. So for each component, sort its characters and place them into its sorted index positions in order: smallest character into the smallest index.

</details>

<details>
<summary>Hint 6 · What to track</summary>

Keep a parent array for Union-Find, using path compression and union by rank or size. Then group by root: for each root, store the list of indices it owns (already increasing if you scan indices in order) and the multiset of characters at those indices.

</details>

<details>
<summary>Hint 7 · Approach</summary>

Initialize each index as its own parent.
Union the two endpoints of every pair.
Scan indices 0..n-1, appending each index and its character to the group of its root.
For each group, sort its characters; a 26-bucket count also works.
Assign the sorted characters to the group's indices in increasing order.
Build and return the result string.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

The trickiest part is realizing that connectivity, not individual pairs, defines what can move where; also remember to call find on every index during grouping, not just on stored parents. Handle an empty pairs list (return s unchanged), self-pairs like [i,i], and duplicate pairs, all of which Union-Find absorbs naturally. Time is `O((n + m) α(n) + n log n)`, or `O(n + m)` with counting sort per group. Space is `O(n)`.

</details>

## My solution

| Language | Runtime | Memory | Tests passed | Attempts | Hints used | Accepted on |
| --- | --- | --- | --- | --- | --- | --- |
| C++ |   |   |   | 1 | 0 of 8 | 2026-12-02 |

```cpp
class Solution {
public:

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();
        vector<vector<int>> adj(n);
        for(int i=0;i<pairs.size();i++)
        {
            int x = pairs[i][0];
            int y = pairs[i][1];
            adj[x].push_back(y);
            adj[y].push_back(x);
        }
        vector<bool> vis(n,false);
        for(int i=0;i<n;i++)
        {
            if(vis[i])  continue;
            
            vis[i]=true;
            queue<int> q;
            q.push(i);
            string str="";
            str+=s[i];
            vector<int> ind;
            ind.push_back(i);
            while(!q.empty())
            {
                int x = q.front();
                q.pop();
                for(int j=0;j<adj[x].size();j++)
                {
                    if(vis[adj[x][j]]==false)
                    {
                        q.push(adj[x][j]);
                        vis[adj[x][j]]=true;
                        ind.push_back(adj[x][j]);
                        str+=s[adj[x][j]];
                    }
                }
            }
            sort(ind.begin(),ind.end());
            sort(str.begin(),str.end());
            for(int j=0;j<ind.size();j++)
            {
                s[ind[j]] = str[j];
            }
        }
        return s;
    }
};
```

## Test cases

**Normal cases**

| Input | Expected | What it checks |
| --- | --- | --- |
| s = "zxyabc"<br>pairs = [[0,2],[2,4],[1,5]] | "bcyxaz" | Two components {0,2,4} and {1,5}, each sorted independently while index 3 stays fixed. |
| s = "leetcode"<br>pairs = [[0,7],[7,3],[1,6]] | "eeetcodl" | Chained pairs form one component of non-adjacent indices plus a separate pair. |
| s = "hello"<br>pairs = [[0,1],[1,2],[2,3],[3,4]] | "ehllo" | All indices connected, so the whole string is sorted. |
| s = "udyyek"<br>pairs = [[3,3],[3,0],[5,1],[3,1],[3,4],[3,5]] | "deykuy" | Component {0,1,3,4,5} includes a self-loop pair; index 2 stays fixed. |
| s = "bdca"<br>pairs = [[1,3]] | "bacd" | A single swap pair improves the string. |

**Edge cases**

| Case | Input | Expected | Why it matters |
| --- | --- | --- | --- |
| Single character | s = "a"<br>pairs = [] | "a" | No pairs, string unchanged. |
| No pairs | s = "dcba"<br>pairs = [] | "dcba" | No swaps are possible. |
| All equal characters | s = "aaaa"<br>pairs = [[0,1],[2,3]] | "aaaa" | Result is the same as the input. |
| Duplicate pairs | s = "ba"<br>pairs = [[0,1],[1,0],[0,1]] | "ab" | Repeated and reversed pairs are handled. |
| Self-loops only | s = "cab"<br>pairs = [[1,1],[2,2]] | "cab" | No effective swaps. |
| Already sorted | s = "abc"<br>pairs = [[0,2]] | "abc" | Already the smallest string. |
| Reverse sorted | s = "zyx"<br>pairs = [[0,2],[0,1]] | "xyz" | A fully connected component gets fully sorted; large case would be n=10^5 with 10^5 pairs. |

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
