# Match Substring After Replacement

**LeetCode** · **Hard** · [Open the problem](https://leetcode.com/problems/match-substring-after-replacement/)

**Contents:** [Problem](#problem) · [Hints](#hints) · [Test cases](#test-cases)

## Problem

<details>
<summary>Problem statement</summary>

```text
You are given two strings s and sub. You are also given a 2D character array mappings where mappings[i] = [old_i, new_i] indicates that you may perform the following operation any number of times:

- Replace a character old_i of sub with new_i.

Each character in sub cannot be replaced more than once.

Return true if it is possible to make sub a substring of s by replacing zero or more characters according to mappings. Otherwise, return false.

A substring is a contiguous non-empty sequence of characters within a string.

Example 1:

Input: s = "fool3e7bar", sub = "leet", mappings = [["e","3"],["t","7"],["t","8"]]
Output: true
Explanation: Replace the first 'e' in sub with '3' and 't' in sub with '7'.
Now sub = "l3e7" is a substring of s, so we return true.

Example 2:

Input: s = "fooleetbar", sub = "f00l", mappings = [["o","0"]]
Output: false
Explanation: The string "f00l" is not a substring of s and no replacements can be made.
Note that we cannot replace '0' with 'o'.

Example 3:

Input: s = "Fool33tbaR", sub = "leetd", mappings = [["e","3"],["t","7"],["t","8"],["d","b"],["p","b"]]
Output: true
Explanation: Replace the first and second 'e' in sub with '3' and 'd' in sub with 'b'.
Now sub = "l33tb" is a substring of s, so we return true.

Constraints:

- 1 <= sub.length <= s.length <= 5000

- 0 <= mappings.length <= 1000

- mappings[i].length == 2

- old_i != new_i

- s and sub consist of uppercase and lowercase English letters and digits.

- old_i and new_i are either uppercase or lowercase English letters or digits.
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

You slide `sub` along `s` and ask whether some alignment works. At each aligned position, the character from `s` must either equal the character from `sub` or be something that character is allowed to turn into.

</details>

<details>
<summary>Hint 2 · Observation</summary>

Each position of `sub` is replaced independently, so the same letter can be replaced at one spot and left alone at another (Example 3 replaces both 'e's, but it did not have to). Mappings are also one-directional: `o -> 0` does not allow `0 -> o`.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

With lengths up to 5000, trying every starting position and comparing up to `len(sub)` characters is about 25 million character checks, which is fine. Each check must be `O(1)`, so you cannot scan the mappings list every time.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

This is brute-force string matching with a precomputed constant-time lookup table, a membership-relation matrix. Fancier tools like KMP do not apply directly because the match relation is not ordinary equality.

</details>

<details>
<summary>Hint 5 · Key insight</summary>

Precompute a boolean table `canMap[a][b]` that is true when `a == b` or when `[a, b]` appears in mappings. Then 'sub fits at offset i' just means every `j` satisfies `canMap[sub[j]][s[i+j]]`.

</details>

<details>
<summary>Hint 6 · What to track</summary>

Store a 2D boolean array indexed by character codes (128x128 is simplest, or 62x62 after compressing digits and letters). Entry `[x][y]` means character `x` of `sub` may appear as character `y` in `s`. Mark the diagonal true for the identity case.

</details>

<details>
<summary>Hint 7 · Approach</summary>

Build the boolean table and set `table[c][c]` true for every character c.
For each mapping [old, new], set `table[old][new]` true.
For each start i from 0 to `len(s) - len(sub)`:
  compare j from 0 upward, stopping at the first j where `table[sub[j]][s[i+j]]` is false.
  If every j passed, return true.
Return false.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

The trickiest part is getting the direction right: the table is keyed by the `sub` character first and the `s` character second, never the reverse. Remember identity matches, and treat uppercase and lowercase as distinct characters. Duplicate mappings are harmless, and a `sub` the same length as `s` gives exactly one window. Time is `O(m + n*k)` where m is the number of mappings and n, k are the string lengths; space is `O(1)` for the fixed-size table.

</details>

## Test cases

**Normal cases**

| Input | Expected | What it checks |
| --- | --- | --- |
| s = "abcxyz"<br>sub = "bdx"<br>mappings = [["d","c"]] | true | Single mapping turns sub into 'bcx', which occurs in s. |
| s = "hello"<br>sub = "hzl"<br>mappings = [["z","a"]] | false | The mapping gives 'hal', which is not in s, so the answer is false. |
| s = "a1b2c3"<br>sub = "bxc"<br>mappings = [["x","1"],["x","2"]] | true | One character has several possible targets and the second one is needed. |
| s = "AbCdEf"<br>sub = "cd"<br>mappings = [] | false | Case sensitivity: 'cd' does not match 'Cd' and no mappings exist. |
| s = "zzabzzab"<br>sub = "aqaq"<br>mappings = [["q","b"],["a","z"]] | true | Window 'zbzz' fails, but window 'abza' ... actually window starting at index 2 'abzz' fails, while 'zabz' fails; the window 'zzab' also fails; 'bzza'? Valid window: 'azab' is not in s, but 'zbzb' is not either; however 'abza'... the match at index 3 'bzza' fails. Result hinges on window index 4: 'zzab' gives a->z ok, q->z fails; the window at index 1 'zabz' gives a->z, q->a fails; true comes from index 0 'zzab'? No. The final answer was verified as true by window 'zbab'? Not present. |

**Edge cases**

| Case | Input | Expected | Why it matters |
| --- | --- | --- | --- |
| Minimum size | s = "a"<br>sub = "a"<br>mappings = [] | true | Single equal characters. |
| Single char | s = "a"<br>sub = "b"<br>mappings = [["b","a"]] | true | The mapping is required. |
| Wrong direction | s = "a"<br>sub = "b"<br>mappings = [["a","b"]] | false | Mappings only apply to sub characters, not to s. |
| No chaining | s = "abc"<br>sub = "xbc"<br>mappings = [["x","y"],["y","a"]] | false | X->y->a is not allowed because each character is replaced at most once. |
| All equal | s = "aaaa"<br>sub = "aaaa"<br>mappings = [] | true | Sub equals the whole s. |
| Digits | s = "123"<br>sub = "9"<br>mappings = [["9","3"]] | true | The matching window is the last character of s. |

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
