# Resulting String After Adjacent Removals

**LeetCode** · **Medium** · [Open the problem](https://leetcode.com/problems/resulting-string-after-adjacent-removals/) · ✅ Solved in C++

**Contents:** [Problem](#problem) · [Hints](#hints) · [My solution](#my-solution) · [Test cases](#test-cases)

## Problem

<details>
<summary>Problem statement</summary>

```text
You are given a string s consisting of lowercase English letters.

You must repeatedly perform the following operation while the string s has at least two consecutive characters:

- Remove the leftmost pair of adjacent characters in the string that are consecutive in the alphabet, in either order (e.g., 'a' and 'b', or 'b' and 'a').

- Shift the remaining characters to the left to fill the gap.

Return the resulting string after no more operations can be performed.

Note: Consider the alphabet as circular, thus 'a' and 'z' are consecutive.

Example 1:

Input: s = "abc"

Output: "c"

Explanation:

- Remove "ab" from the string, leaving "c" as the remaining string.

- No further operations are possible. Thus, the resulting string after all possible removals is "c".

Example 2:

Input: s = "adcb"

Output: ""

Explanation:

- Remove "dc" from the string, leaving "ab" as the remaining string.

- Remove "ab" from the string, leaving "" as the remaining string.

- No further operations are possible. Thus, the resulting string after all possible removals is "".

Example 3:

Input: s = "zadb"

Output: "db"

Explanation:

- Remove "za" from the string, leaving "db" as the remaining string.

- No further operations are possible. Thus, the resulting string after all possible removals is "db".

Constraints:

- 1 <= s.length <= 10^5

- s consists only of lowercase English letters.
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

Keep deleting neighboring letters that sit next to each other in the alphabet, with 'z' and 'a' also counting as neighbors. Always delete the leftmost such pair first, and report what is left when no pair remains.

</details>

<details>
<summary>Hint 2 · Observation</summary>

Deleting a pair can make two letters that used to be apart become adjacent, as in "adcb" where removing "dc" brings 'a' and 'b' together. Also, the leftmost pair always ends at the first position where a letter matches the letter just before it in the part of the string that has already settled.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

With `n` up to `10^5`, repeatedly scanning for the leftmost pair and rebuilding the string costs up to `O(n^2)`, which is too slow. You need about `O(n)`, touching each character a constant number of times.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

This is the classic stack-based adjacent-cancellation pattern, like removing adjacent duplicates or matching parentheses. It fits because each removal only involves the newest surviving character and the incoming one, so the most recent survivor is what matters.

</details>

<details>
<summary>Hint 5 · Key insight</summary>

Process the characters left to right while keeping a reduced prefix that has no removable pairs. A new character can only pair with the last kept character, and if it does, removing both is exactly what the leftmost-first rule would do. That removal exposes the previous kept character for future comparisons.

</details>

<details>
<summary>Hint 6 · What to track</summary>

Keep a stack (or a growable character buffer) holding the surviving characters of the processed prefix, in order. The top is the character that is now directly left of the next incoming letter. Two letters are consecutive when the absolute difference of their alphabet indices is 1 or 25.

</details>

<details>
<summary>Hint 7 · Approach</summary>

Start with an empty stack.
For each character c in s:
  If the stack is non-empty and the top is consecutive with c (difference 1 or 25), pop the top and discard c.
  Otherwise push c.
After the loop, read the stack from bottom to top to form the answer.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

The trickiest step is the circular check: 'a' and 'z' differ by 25 and must count as consecutive, while equal letters (difference 0) must not. Handle an empty result (return ""), single-character input, and inputs where nothing cancels. Each character is pushed and popped at most once, giving `O(n)` time and `O(n)` space for the stack.

</details>

## My solution

| Language | Runtime | Memory | Tests passed | Attempts | Hints used | Accepted on |
| --- | --- | --- | --- | --- | --- | --- |
| C++ |   |   |   | 1 | 0 of 8 | 2026-12-05 |

```cpp
class Solution {
public:
    string resultingString(string s) {
        int n = s.length();
        stack<char> st;
        for(int i=0;i<n;i++)
        {
            if(!st.empty())
            {
                int x = (abs(st.top()-s[i]));
                if(x==1 || x==25)
                {
                    st.pop();
                }
                else
                {
                    st.push(s[i]);
                }
            }
            else
            {
                st.push(s[i]);
            }
        }
        string ans = "";
        while(!st.empty())
        {
            ans.push_back(st.top());
            st.pop();
        }
        reverse(ans.begin(),ans.end());
        return ans;
    }
};
```

## Test cases

**Normal cases**

| Input | Expected | What it checks |
| --- | --- | --- |
| s = "bcda" | "da" | Removes one pair, leaving a non-consecutive remainder. |
| s = "abcd" | "" | Sequential pairs removed entirely. |
| s = "acebd" | "acebd" | No adjacent consecutive letters, so nothing is removed. |
| s = "xyzab" | "b" | Includes the circular z-a removal. |
| s = "cbad" | "ad" | Descending-order pair removal. |

**Edge cases**

| Case | Input | Expected | Why it matters |
| --- | --- | --- | --- |
| Single element | s = "a" | "a" | Nothing can be removed. |
| Wraparound | s = "az" | "" | A and z count as consecutive. |
| All equal | s = "aaaa" | "aaaa" | Identical letters are not consecutive. |
| Reverse sorted | s = "zyxw" | "" | All letters pair off. |
| Repeated pattern | s = "abab" | "" | Pairs removed repeatedly. |
| No valid removal | s = "acca" | "acca" | The result is unchanged. |
| Full removal | s = "bacd" | "" | Two independent pairs removed. |

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
