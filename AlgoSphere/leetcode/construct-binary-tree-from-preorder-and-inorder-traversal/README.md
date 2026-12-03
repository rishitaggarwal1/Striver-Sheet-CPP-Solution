# Construct Binary Tree from Preorder and Inorder Traversal

**LeetCode** · **Medium** · [Open the problem](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/)

## Problem

<details>
<summary>Problem statement</summary>

```text
Given two integer arrays preorder and inorder where preorder is the preorder traversal of a binary tree and inorder is the inorder traversal of the same tree, construct and return the binary tree.

Example 1:

Input: preorder = [3,9,20,15,7], inorder = [9,3,15,20,7]
Output: [3,9,20,null,null,15,7]

Example 2:

Input: preorder = [-1], inorder = [-1]
Output: [-1]

Constraints:

- 1 <= preorder.length <= 3000

- inorder.length == preorder.length

- -3000 <= preorder[i], inorder[i] <= 3000

- preorder and inorder consist of unique values.

- Each value of inorder also appears in preorder.

- preorder is guaranteed to be the preorder traversal of the tree.

- inorder is guaranteed to be the inorder traversal of the tree.
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

You are given two different orderings of the same tree's nodes: one that lists each node before its subtrees, and one that lists each node between its left and right subtrees. Use both orderings together to rebuild the exact tree shape.

</details>

<details>
<summary>Hint 2 · Observation</summary>

In Example 1, `preorder[0] = 3` is the root. Find 3 in `inorder`: everything to its left (`[9]`) belongs to the left subtree, and everything to its right (`[15,20,7]`) belongs to the right subtree. The sizes of those two groups also tell you how to split the rest of `preorder`.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

With `n` up to 3000, scanning `inorder` to find the root at every node costs `O(n^2)` in the worst case, about 9 million steps. That passes, but an `O(n)` solution is easy to reach by removing that repeated search.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

This is divide and conquer with recursion. Each subtree appears as a contiguous block in both traversals, so you can solve the same problem on smaller ranges.

</details>

<details>
<summary>Hint 5 · Key insight</summary>

The values are unique, so precompute a map from each value to its index in `inorder`. Each root lookup then takes constant time. Also, preorder visits roots in the exact order your recursion creates nodes (root, then left, then right). A single advancing pointer into `preorder` can therefore hand out roots without slicing arrays.

</details>

<details>
<summary>Hint 6 · What to track</summary>

Track a hash map `value -> inorder index` and a shared counter `preIdx` pointing at the next unused root in `preorder`. Each recursive call receives a range `[lo, hi]` of `inorder` indices that defines the current subtree.

</details>

<details>
<summary>Hint 7 · Approach</summary>

Build the map from value to index over `inorder`.
Set `preIdx = 0` and call build on the range `(0, n-1)`.
In build: if `lo > hi`, return an empty node.
Take `preorder[preIdx]` as the root value, then increment `preIdx`.
Look up the root's position `m` in `inorder`.
Build the left child from `(lo, m-1)`, then the right child from `(m+1, hi)`.
Return the root.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

The trickiest part is order: you must build the left subtree before the right one, or the shared `preIdx` will hand out the wrong roots. Handle an empty range by returning null. A single-node tree should work naturally, and skewed trees cause recursion depth up to `n` (3000 is fine, or convert to an iterative stack). Time is `O(n)`, and space is `O(n)` for the map plus recursion depth up to `O(n)`.

</details>

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
