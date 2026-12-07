// Unique Paths (LeetCode, Medium)
// https://leetcode.com/problems/unique-paths/
// My accepted solution · 2026-12-07

class Solution {
public:
    bool check(int i, int j, int m, int n)
    {
        return i<m && j<n;
    }
    int func(int i, int j, int m, int n, vector<vector<int>>& dp)
    {
        if(i==m-1 && j==n-1)
            return dp[i][j]=1;
        if(dp[i][j]!=-1)    return dp[i][j];
        int l=0,r=0;
        if(check(i+1,j,m,n))
            l=func(i+1,j,m,n,dp);
        if(check(i,j+1,m,n))
            r=func(i,j+1,m,n,dp);
        return dp[i][j]=l+r;
    }
    int uniquePaths(int m, int n) {
        vector<vector<int>> dp(m,vector<int>(n,-1));
        func(0,0,m,n,dp);
        return dp[0][0];
    }
};
