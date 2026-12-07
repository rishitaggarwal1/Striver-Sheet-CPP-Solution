# Longest Palindromic Substring

**LeetCode** · **Medium** · [Open the problem](https://leetcode.com/problems/longest-palindromic-substring/)

**Contents:** [Problem](#problem) · [Hints](#hints) · [Test cases](#test-cases)

## Problem

<details>
<summary>Problem statement</summary>

```text
Given a string s, return the longest palindromic substring in s.

Example 1:

Input: s = "babad"
Output: "bab"
Explanation: "aba" is also a valid answer.

Example 2:

Input: s = "cbbd"
Output: "bb"

Constraints:

- 1 <= s.length <= 1000

- s consist of only digits and English letters.
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

Among all contiguous pieces of the string, find the longest one that reads the same forwards and backwards. If several have the same maximum length, any one of them is fine.

</details>

<details>
<summary>Hint 2 · Observation</summary>

Every palindrome is symmetric around a center. In "babad", "bab" is centered on a single character, but in "cbbd", "bb" is centered between two characters. So the center can be a character or the gap between two characters.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

With `n` up to 1000, checking every substring and testing it for palindrome is `O(n^3)`, about a billion operations, which is too slow. An `O(n^2)` approach is about a million operations and is comfortably fast.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

This is an expand-around-center problem. Palindromes grow outward symmetrically, so you can build them from the middle instead of testing every substring. (Interval DP also works in `O(n^2)` time, but it uses more memory.)

</details>

<details>
<summary>Hint 5 · Key insight</summary>

If `s[l..r]` is a palindrome and `s[l-1] == s[r+1]`, then `s[l-1..r+1]` is also a palindrome. So from each center, keep expanding while the two outer characters match. The first mismatch gives the longest palindrome for that center.

</details>

<details>
<summary>Hint 6 · What to track</summary>

Track only the start index and the length (or end index) of the best palindrome found so far. For each center, the expansion uses two pointers `l` and `r` that move outward.

</details>

<details>
<summary>Hint 7 · Approach</summary>

For each index `i`:
Expand with `l = i`, `r = i` (odd-length center).
Expand with `l = i`, `r = i + 1` (even-length center).
While both pointers are in bounds and `s[l] == s[r]`, move `l` left and `r` right.
After the loop stops, the palindrome is `s[l+1..r-1]`, with length `r - l - 1`.
If this is longer than the best so far, update the best start and length.
Return the substring for the best start and length.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

The trickiest step is the off-by-one after expansion: the loop overshoots by one on each side, so the real bounds are `l+1` and `r-1`. Do not forget the even-length centers, or inputs like "cbbd" will fail. A single-character string, or one with no repeated neighbors, returns a length-1 answer, and an all-identical string returns the whole string. Time is `O(n^2)` and extra space is `O(1)`. Manacher's algorithm reaches `O(n)` but is not needed here.

</details>

## Test cases

**Normal cases**

| Input | Expected | What it checks |
| --- | --- | --- |
| s = "forgeeksskeegfor" | "geeksskeeg" | Even-length palindrome in the middle. |
| s = "abacdfgdcaba" | "aba" | Reversed substring trap; true palindrome is short. |
| s = "racecarxyz" | "racecar" | Odd palindrome at start. |
| s = "abcbaxyzzyxq" | "xyzzyx" | Longer even palindrome beats shorter odd one. |
| s = "a1b2b1c" | "1b2b1" | Mixed digits and letters. |

**Edge cases**

| Case | Input | Expected | Why it matters |
| --- | --- | --- | --- |
| Single char | s = "z" | "z" | Minimum length. |
| All equal | s = "aaaa" | "aaaa" | Whole string. |
| Two distinct chars | s = "ab" | "a" | First char returned. |
| Digits only | s = "12321" | "12321" | Whole string palindrome. |
| No repeats | s = "abcdef" | "a" | Any single char, first typically. |
| Case sensitivity | s = "Aba" | "A" | 'A' != 'a'. |

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
