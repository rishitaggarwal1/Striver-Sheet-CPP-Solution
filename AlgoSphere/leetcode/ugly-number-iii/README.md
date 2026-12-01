# Ugly Number III

**LeetCode** · **Medium** · [Open the problem](https://leetcode.com/problems/ugly-number-iii/) · ✅ Solved in C++

**Contents:** [Problem](#problem) · [Hints](#hints) · [My solution](#my-solution) · [Test cases](#test-cases)

## Problem

<details>
<summary>Problem statement</summary>

```text
An ugly number is a positive integer that is divisible by a, b, or c.

Given four integers n, a, b, and c, return the n^th ugly number.

Example 1:

Input: n = 3, a = 2, b = 3, c = 5
Output: 4
Explanation: The ugly numbers are 2, 3, 4, 5, 6, 8, 9, 10... The 3^rd is 4.

Example 2:

Input: n = 4, a = 2, b = 3, c = 4
Output: 6
Explanation: The ugly numbers are 2, 3, 4, 6, 8, 9, 10, 12... The 4^th is 6.

Example 3:

Input: n = 5, a = 2, b = 11, c = 13
Output: 10
Explanation: The ugly numbers are 2, 4, 6, 8, 10, 11, 12, 13... The 5^th is 10.

Constraints:

- 1 <= n, a, b, c <= 10^9

- 1 <= a * b * c <= 10^18

- It is guaranteed that the result will be in range [1, 2 * 10^9].
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

Picture all positive integers that are multiples of at least one of `a`, `b`, or `c`, sorted in increasing order. You need the value at position `n` in that list, counting from 1.

</details>

<details>
<summary>Hint 2 · Observation</summary>

Look at Example 2: 4 is a multiple of both 2 and 4, yet it appears only once in the list. Numbers divisible by several of `a`, `b`, `c` must be counted once, so overlaps between the three sequences matter.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

`n` and the answer can reach about `2 * 10^9`, so stepping through candidates one by one, or merging the three multiple sequences with pointers, is far too slow. You need something roughly logarithmic in the answer's range, with constant work per step.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

This is binary search on the answer. The function "how many ugly numbers are `<= x`" never decreases as `x` grows, so you can search for the smallest `x` where that count reaches `n`.

</details>

<details>
<summary>Hint 5 · Key insight</summary>

The number of ugly numbers `<= x` has a closed form by inclusion-exclusion: `x/a + x/b + x/c - x/lcm(a,b) - x/lcm(a,c) - x/lcm(b,c) + x/lcm(a,b,c)`, using integer division. Compute each lcm as `p / gcd(p,q) * q`.

</details>

<details>
<summary>Hint 6 · What to track</summary>

Precompute the three pairwise lcms and the triple lcm once. During the search, keep only the bounds `lo` and `hi`, where the answer is known to lie in `[lo, hi]`. Every count is a fresh O(1) evaluation of the formula.

</details>

<details>
<summary>Hint 7 · Approach</summary>

Compute `ab = lcm(a,b)`, `ac = lcm(a,c)`, `bc = lcm(b,c)`, and `abc = lcm(ab, c)`.
Set `lo = 1` and `hi = 2 * 10^9`.
While `lo < hi`, take `mid` halfway between them.
If `count(mid) >= n`, set `hi = mid`.
Otherwise set `lo = mid + 1`.
Return `lo`.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

The trickiest part is overflow. Use 64-bit integers everywhere, and divide by the gcd before multiplying when computing an lcm. The triple lcm can exceed `2 * 10^9` by a lot, but that is harmless because the division term just becomes 0; you may also cap it. Searching for the smallest `x` with `count >= n` guarantees the result is itself ugly. Equal values like `a == b` or a value of 1 are handled automatically by inclusion-exclusion. Time is `O(log(2*10^9))` steps, about 31, plus the gcd work. Space is `O(1)`.

</details>

## My solution

| Language | Runtime | Memory | Tests passed | Attempts | Hints used | Accepted on |
| --- | --- | --- | --- | --- | --- | --- |
| C++ |   |   |   | 1 | 0 of 8 | 2026-12-01 |

```cpp
#define ll long long
class Solution {
public:
    long long gcd(long long a, long long b) {
        while (b != 0) {
            long long temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    }
    ll lcm(ll a, ll b)
    {
        if(a==0 || b==0)
            return 0;
        return abs(a/gcd(a,b) * b);
    }
    int checkugly(ll n, ll a, ll b, ll c)
    {
        ll x = n/a + n/b + n/c - n/lcm(a,b) - n/lcm(a,c) -n/lcm(b,c) + n/lcm(c,lcm(a,b));
        return (int)x;
    }
    int nthUglyNumber(int n, int a, int b, int c) {
        int l=1, r=2*1e9;
        while(l<=r)
        {
            int m = l + (r-l)/2;
            int x = checkugly(m,a,b,c);
            if(x>=n)
            {
                r=m-1;
            }
            else
                l=m+1;
        }
        return l;
    }
};
```

## Test cases

**Normal cases**

| Input | Expected | What it checks |
| --- | --- | --- |
| n = 7<br>a = 2<br>b = 3<br>c = 5 | 9 | Basic mixed divisors. |
| n = 6<br>a = 3<br>b = 5<br>c = 7 | 10 | Odd coprime divisors. |
| n = 5<br>a = 4<br>b = 6<br>c = 10 | 12 | Non-coprime divisors needing lcm. |
| n = 10<br>a = 2<br>b = 4<br>c = 8 | 20 | Divisors that are multiples of each other. |
| n = 8<br>a = 5<br>b = 7<br>c = 11 | 21 | Larger primes. |

**Edge cases**

| Case | Input | Expected | Why it matters |
| --- | --- | --- | --- |
| Minimum values | n = 1<br>a = 1<br>b = 1<br>c = 1 | 1 | All ones. |
|   | n = 1000000000<br>a = 2<br>b = 2<br>c = 2 | 2000000000 | All equal, max result bound. |
| Max divisors | n = 1<br>a = 1000000000<br>b = 1000000000<br>c = 1000000000 | 1000000000 | Product reaches overflow range. |
| Divisor one | n = 1000000000<br>a = 1<br>b = 1000000000<br>c = 1000000000 | 1000000000 | Every integer counts. |
| First element | n = 1<br>a = 7<br>b = 3<br>c = 5 | 3 | Smallest divisor, unsorted input. |
| Pairwise shared factors | n = 5<br>a = 6<br>b = 10<br>c = 15 | 18 | Inclusion-exclusion with lcm. |
| Large lcm overflow | n = 1000000000<br>a = 2<br>b = 217983653<br>c = 336916467 | 1999999984 | Lcm of b and c exceeds 32-bit. |

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
