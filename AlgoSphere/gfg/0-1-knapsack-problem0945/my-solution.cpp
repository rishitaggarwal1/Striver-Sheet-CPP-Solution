// 0 - 1 Knapsack Problem (GeeksforGeeks, Medium)
// https://www.geeksforgeeks.org/problems/0-1-knapsack-problem0945/1
// My accepted solution · 2026-11-30 · runtime 0.22 s

class Solution {
  public:
    int knapsack(int W, vector<int> &val, vector<int> &wt) {
        // code here
        int n = wt.size();
        vector<vector<int>> dp(n+1,vector<int>(W+1,0));
        for(int i=1;i<=n;i++)
        {
            for(int j=0;j<=W;j++)
            {
                int nt = dp[i-1][j];
                int t = wt[i-1]<=j ? val[i-1] + dp[i-1][j-wt[i-1]]:-1;
                dp[i][j] = max(nt,t);
            }
        }
        return dp[n][W];
    }
};
