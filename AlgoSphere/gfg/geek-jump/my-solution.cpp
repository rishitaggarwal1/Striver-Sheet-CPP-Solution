// Frog Jump (GeeksforGeeks, Medium)
// https://www.geeksforgeeks.org/problems/geek-jump/1
// My accepted solution · 2026-11-30

class Solution {
  public:
    int func(int i, vector<int>& height)
    {
        int n=height.size()-1;
        if(i==n)
        {
            return 0;
        }
        int o = abs(height[i]-height[i+1]) + func(i+1,height);
        int t = i<=n-2?abs(height[i]-height[i+2]) + func(i+2,height):INT_MAX;
        return min(o,t);
    }
    int minCost(vector<int>& height) {
        // Code here
        int n = height.size();
        vector<int> dp(n,0);
        dp[1] = abs(height[0] - height[1]);
        for(int i=2;i<n;i++)
        {
            int o = abs(height[i]-height[i-1]) + dp[i-1];
            int t = abs(height[i]-height[i-2]) + dp[i-2];
            dp[i] = min(o,t);
        }
        return dp[n-1];
    }
};
