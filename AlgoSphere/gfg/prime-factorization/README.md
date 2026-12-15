# All Prime Factors in Sorted Order

**GeeksforGeeks** · **Easy** · [Open the problem](https://www.geeksforgeeks.org/problems/prime-factorization/1) · ✅ Solved in C++ · 0.01 s

**Contents:** [Problem](#problem) · [Hints](#hints) · [My solution](#my-solution) · [Test cases](#test-cases)

## Problem

<details>
<summary>Problem statement</summary>

```text
Given a number n find the prime factorization of the number.

Note: Print the prime factors in non-decreasing order.

Examples:

Input: n = 100
Output: 2 2 5 5
Explanation: 100 = 2 * 2 * 5 * 5

Input: n = 27
Output: 3 3 3
Explanation: 27 = 3 * 3 * 3

Constraint:
2 <= n <= 200
```

</details>

## Hints

Try the problem first. When you're stuck, open one hint at a time; each one gives away a little more.

<details>
<summary>Hint 1 · Restate</summary>

You need to break `n` into a product of primes and list every prime as many times as it appears, smallest first. For example, 100 becomes 2, 2, 5, 5.

</details>

<details>
<summary>Hint 2 · Observation</summary>

Look at the outputs: repeated factors show up back to back, like 3 3 3 for 27. Each time you peel off a small divisor, what remains is smaller but still made of the same primes. If you always remove the smallest divisor first, the output comes out already sorted.

</details>

<details>
<summary>Hint 3 · Constraints</summary>

With `n` at most 200, almost anything works, even testing every number up to `n`. The method that scales is to only test divisors up to `sqrt(n)`, which is `O(sqrt(n))`, and that is what interviewers expect.

</details>

<details>
<summary>Hint 4 · Pattern</summary>

This is trial division. You test candidate divisors in increasing order and keep dividing by each one while it fits, which gives the factors in sorted order naturally.

</details>

<details>
<summary>Hint 5 · Key insight</summary>

If you divide out every factor of 2 before moving on to 3, then 4, 6, 8 and other composites can never divide what is left. So any candidate that still divides the remaining number must be prime. You also only need candidates while `d * d <= remaining`. Whatever is left above 1 after that loop is itself a prime.

</details>

<details>
<summary>Hint 6 · What to track</summary>

Track two things: the current remaining value of `n`, which shrinks with each division, and the current candidate divisor `d`, starting at 2. Keep a list of the factors found so far, in the order you find them.

</details>

<details>
<summary>Hint 7 · Approach</summary>

Set `d` to 2.
While `d * d <= n`:
  while `n` is divisible by `d`, add `d` to the list and divide `n` by `d`.
  increase `d` by 1.
If `n > 1` after the loop, add `n` to the list.
Return the list.

</details>

<details>
<summary>Hint 8 · Edge cases & complexity</summary>

The trickiest step is the leftover prime: for a prime input like 7, or a number like 2*97=194, the loop ends with a remainder greater than 1, and you must still add it. Use an inner while, not an if, so repeated factors are all captured. Recheck the `d * d <= n` condition against the shrinking `n`. Time is `O(sqrt(n))` and extra space is `O(log n)` for the output list, since a number has at most `log2(n)` prime factors.

</details>

## My solution

| Language | Runtime | Memory | Tests passed | Attempts | Hints used | Accepted on |
| --- | --- | --- | --- | --- | --- | --- |
| C++ | 0.01 s |   | 207 / 207 | 1 | 0 of 8 | 2026-12-15 |

```cpp
vector<int> sieve(int limit)
{
    vector<int> spf(limit+1,0);
    for(int i=2;i<=limit;i++)
    {
        if(spf[i]!=0)   continue;
        spf[i]=i;
        for(int p=i*i;p<=limit;p+=i)
        {
            if(spf[p]==0)
                spf[p]=i;
        }
    }
    return spf;
}
void printPrimeFactorization(int n) {
    // code here
    vector<int> spf = sieve(n);
    while(n>1)
    {
        int f = spf[n];
        cout<<f<<" ";
        n=n/f;
    }
    return;
}
```

## Test cases

**Normal cases**

| Input | Expected | What it checks |
| --- | --- | --- |
| n = 60 | 2 2 3 5 | Mixed small primes with a repeated factor. |
| n = 84 | 2 2 3 7 | Composite with factors 2, 3 and 7. |
| n = 45 | 3 3 5 | Odd composite number. |
| n = 143 | 11 13 | Product of two distinct primes. |
| n = 98 | 2 7 7 | Repeated larger prime factor. |

**Edge cases**

| Case | Input | Expected | Why it matters |
| --- | --- | --- | --- |
| Minimum n | n = 2 | 2 | Smallest prime. |
| Maximum n | n = 200 | 2 2 2 5 5 | Upper constraint bound. |
| Large prime | n = 199 | 199 | The number itself is the only factor. |
| Power of two | n = 128 | 2 2 2 2 2 2 2 | Many repeated factors. |
| Prime square | n = 169 | 13 13 | Factor equals the square root. |
| Large leftover prime | n = 194 | 2 97 | Remaining factor exceeds the square root. |

---

<sub>Notes made with **AlgoSphere**, designed and built by **Rishit Aggarwal** · [LinkedIn](https://www.linkedin.com/in/rishit-aggarwal/) · [GitHub](https://github.com/rishitaggarwal1) · [Medium](https://medium.com/@rishitaggarwal1)</sub>
