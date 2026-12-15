# Binary Tree Zigzag Level Order Traversal

**LeetCode** · **Medium** · [Open the problem](https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/)

**Contents:** [Problem](#problem) · [Hints](#hints) · [Test cases](#test-cases)

## Problem

<details>
<summary>Problem statement</summary>

```text
Given the root of a binary tree, return the zigzag level order traversal of its nodes' values. (i.e., from left to right, then right to left for the next level and alternate between).

Example 1:

Input: root = [3,9,20,null,null,15,7]
Output: [[3],[20,9],[15,7]]

Example 2:

Input: root = [1]
Output: [[1]]

Example 3:

Input: root = []
Output: []

Constraints:

- The number of nodes in the tree is in the range [0, 2000].

- -100 <= Node.val <= 100
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

Group the tree's values by depth. The first row is read left to right, the next row right to left, and the direction keeps flipping on every row after that.

</details>

<details>
<summary>Hint 2 · Observation</summary>

In Example 1, level 1 holds 9 and 20 as they sit left to right, yet the output lists them as [20,9]. Only the order inside a row changes; which nodes belong to which row stays exactly the same.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

With at most 2000 nodes, any approach that visits each node a constant number of times, `O(n)`, is easily fast enough. The real challenge is organizing nodes by depth, not speed.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

This is breadth-first search (level order traversal) using a queue. Processing the queue one full level at a time gives you each row's nodes together.

</details>

<details>
<summary>Hint 5 · Key insight</summary>

Always enqueue children in the normal left-then-right order, so the traversal itself never changes. Only the way you write values into the current row's list alternates: append normally on even levels, and on odd levels either fill the row from the back or reverse it once it is complete.

</details>

<details>
<summary>Hint 6 · What to track</summary>

Track a queue holding the nodes of the current level and a boolean flag for whether this row runs left to right. Also keep a result list of rows, and for each level note the queue's size at the start so you know how many nodes belong to it.

</details>

<details>
<summary>Hint 7 · Approach</summary>

If root is null, return an empty list.
Put root in the queue and set leftToRight to true.
While the queue is not empty, record its size k and make a row of length k.
Pop k nodes. Place node i at index i if leftToRight, otherwise at index k-1-i.
Push each popped node's non-null left child, then its right child.
Add the row to the result and flip leftToRight.
Return the result.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

The trickiest step is capturing the level size before popping, so that children added during the loop are not mixed into the current row. Edge cases: an empty tree returns [], a single node returns [[val]], and skewed trees produce rows of length one. Time is `O(n)` and space is `O(n)` for the queue and the output.

</details>

## Test cases

**Normal cases**

| Input | Expected | What it checks |
| --- | --- | --- |
| root = [1,2,3,4,5,6,7] | [[1],[3,2],[4,5,6,7]] | Complete tree of three levels alternates direction. |
| root = [1,2,3,4,null,null,5] | [[1],[3,2],[4,5]] | Sparse third level read left to right. |
| root = [1,2,3,4,5,6,7,8,9,10,11,12,13,14,15] | [[1],[3,2],[4,5,6,7],[15,14,13,12,11,10,9,8]] | Four levels so the fourth level is reversed. |
| root = [5,3,8,1,4,7,9,null,2] | [[5],[8,3],[1,4,7,9],[2]] | Mixed tree with a single deep node. |
| root = [0,-1,2,null,-3,4] | [[0],[2,-1],[-3,4]] | Negative and zero values with gaps. |

**Edge cases**

| Case | Input | Expected | Why it matters |
| --- | --- | --- | --- |
| Empty tree | root = [] | [] | Returns empty list. |
| Single node | root = [-100] | [[-100]] | Minimum value. |
| Left skewed | root = [1,2,null,3,null,4] | [[1],[2],[3],[4]] | One node per level. |
| Right skewed | root = [1,null,2,null,3] | [[1],[2],[3]] | One node per level. |
| All equal values | root = [7,7,7,7,7] | [[7],[7,7],[7,7]] | Duplicates kept. |
| Two levels | root = [100,99,98] | [[100],[98,99]] | Second level reversed, max values. |

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
