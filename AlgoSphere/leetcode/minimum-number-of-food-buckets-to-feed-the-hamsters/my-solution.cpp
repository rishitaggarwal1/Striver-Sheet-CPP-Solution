// Minimum Number of Food Buckets to Feed the Hamsters (LeetCode, Medium)
// https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/
// My accepted solution · 2026-12-07

class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.length();
        int ans = 0;
        if(n==1 && hamsters[0]=='H')    return -1;
        if(n==1 && hamsters[0]=='.')    return 0;
        for(int i=0;i<n;i++)
        {
            if(hamsters[i]=='H')
            {
                if((i==0 && hamsters[i+1]=='H') || (i==n-1 && hamsters[i-1]=='H'))
                    return -1;
                else if(hamsters[i+1]=='H' && hamsters[i-1]=='H')
                    return -1;
                if((i!=n-1 && hamsters[i+1]=='1') || (i!=0 && hamsters[i-1]=='1'))
                    continue;
                if(i!=n-1 && hamsters[i+1]=='.')
                {
                    hamsters[i+1]='1';
                    ans++;
                }
                else if(i!=0 && hamsters[i-1]=='.')
                {
                    hamsters[i-1]='1';
                    ans++;
                }
            }

        }
        
        return ans;
    }
};
