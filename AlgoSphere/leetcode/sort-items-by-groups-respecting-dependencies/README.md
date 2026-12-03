# Sort Items by Groups Respecting Dependencies

**LeetCode** · **Hard** · [Open the problem](https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/)

**Contents:** [Problem](#problem) · [Hints](#hints) · [Test cases](#test-cases)

## Problem

<details>
<summary>Problem statement</summary>

```text
There are n items each belonging to zero or one of m groups where group[i] is the group that the i-th item belongs to and it's equal to -1 if the i-th item belongs to no group. The items and the groups are zero indexed. A group can have no item belonging to it.

Return a sorted list of the items such that:

- The items that belong to the same group are next to each other in the sorted list.

- There are some relations between these items where beforeItems[i] is a list containing all the items that should come before the i-th item in the sorted array (to the left of the i-th item).

Return any solution if there is more than one solution and return an empty list if there is no solution.

Example 1:

Input: n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3,6],[],[],[]]
Output: [6,3,4,1,5,2,0,7]

Example 2:

Input: n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3],[],[4],[]]
Output: []
Explanation: This is the same as example 1 except that 4 needs to be before 6 in the sorted list.

Constraints:

- 1 <= m <= n <= 3 * 10^4

- group.length == beforeItems.length == n

- -1 <= group[i] <= m - 1

- 0 <= beforeItems[i].length <= n - 1

- 0 <= beforeItems[i][j] <= n - 1

- i != beforeItems[i][j]

- beforeItems[i] does not contain duplicates elements.
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

You must arrange all items in a line so that every item appears after all the items listed as its prerequisites, and all items sharing a group form one unbroken block. If no arrangement satisfies both rules, return an empty list.

</details>

<details>
<summary>Hint 2 · Observation</summary>

Because each group must be contiguous, a dependency between items in different groups really forces one whole group to come before another. A dependency inside one group only affects the order within that block. Items with `group[i] = -1` behave like groups of size one.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

With `n` up to `3 * 10^4` and total dependencies up to roughly `n^2` in the worst case, you need time linear in items plus edges. Trying permutations or repeatedly scanning for a valid next item with backtracking is hopeless.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

This is topological sorting (for example Kahn's algorithm with in-degrees) applied at two levels. The ordering of groups and the ordering of items are each a dependency graph, and a cycle in either one means there is no answer.

</details>

<details>
<summary>Hint 5 · Key insight</summary>

Give every ungrouped item its own new group id (`m`, `m+1`, ...). Then build two graphs: a group graph with an edge from the prerequisite's group to the item's group whenever those groups differ, and an item graph with every item-to-item edge. Topologically sort both, then emit items group by group in the group order, keeping each group's items in the relative order from the item sort.

</details>

<details>
<summary>Hint 6 · What to track</summary>

Store adjacency lists and in-degree arrays for the item graph (size `n`) and for the group graph (size `m` plus the number of ungrouped items). After sorting, keep a bucket per group that collects items in their item-topological order. Each bucket is that group's internal ordering.

</details>

<details>
<summary>Hint 7 · Approach</summary>

Assign fresh group ids to every item whose group is `-1`.
For each item `i` and each `p` in `beforeItems[i]`, add item edge `p -> i`; if their groups differ, add group edge `group[p] -> group[i]`.
Topologically sort the items; if not all `n` items come out, return empty.
Topologically sort the groups; if not all groups come out, return empty.
Walk the sorted items and append each one to its group's bucket.
For each group in group order, append its bucket to the answer.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

The subtle step is handling `-1` items: if you lump them into one shared group, you wrongly force them to be contiguous and can report false cycles. Duplicate group edges only inflate in-degrees consistently, so they are harmless as long as each is added and removed the same number of times. Empty groups simply appear in the group order with empty buckets. Total time and space are `O(n + m + E)`, where `E` is the total length of `beforeItems`.

</details>

## Test cases

**Normal cases**

| Input | Expected | What it checks |
| --- | --- | --- |
| n = 3<br>m = 1<br>group = [-1,-1,-1]<br>beforeItems = [[1],[2],[]] | [2,1,0] | Ungrouped chain of dependencies gives a unique order. |
| n = 4<br>m = 2<br>group = [0,0,1,1]<br>beforeItems = [[1],[],[0],[2]] | [1,0,2,3] | Group order and in-group order are both forced. |
| n = 4<br>m = 2<br>group = [0,0,1,1]<br>beforeItems = [[],[2],[0],[]] | [] | Cycle between groups with no item-level cycle. |
| n = 5<br>m = 1<br>group = [0,-1,0,-1,0]<br>beforeItems = [[1],[],[0],[2],[2]] | [1,0,2,4,3] | Mix of grouped and ungrouped items with a unique valid order. |
| n = 3<br>m = 1<br>group = [0,0,-1]<br>beforeItems = [[1],[0],[]] | [] | Cycle inside a single group. |

**Edge cases**

| Case | Input | Expected | Why it matters |
| --- | --- | --- | --- |
| Single element | n = 1<br>m = 1<br>group = [-1]<br>beforeItems = [[]] | [0] | One ungrouped item. |
| Single element | n = 1<br>m = 1<br>group = [0]<br>beforeItems = [[]] | [0] | One grouped item. |
| Split group | n = 3<br>m = 1<br>group = [0,-1,0]<br>beforeItems = [[],[0],[1]] | [] | An ungrouped item would have to sit between two items of the same group. |
|   | n = 2<br>m = 2<br>group = [1,0]<br>beforeItems = [[1],[]] | [1,0] | Each item in its own group with one dependency. |
| Two-item cycle | n = 2<br>m = 1<br>group = [-1,-1]<br>beforeItems = [[1],[0]] | [] | Ungrouped items depend on each other. |

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
