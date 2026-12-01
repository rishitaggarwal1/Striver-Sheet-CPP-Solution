// Ugly Number III (LeetCode, Medium)
// https://leetcode.com/problems/ugly-number-iii/
// My accepted solution · 2026-12-01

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
