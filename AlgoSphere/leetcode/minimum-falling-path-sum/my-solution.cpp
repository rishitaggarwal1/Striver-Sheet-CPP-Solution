// Minimum Falling Path Sum (LeetCode, Medium)
// https://leetcode.com/problems/minimum-falling-path-sum/
// My accepted solution · 2026-12-07

class Solution {
public:
    bool check(int i, int j, int m, int n)
    {
        return i>=0 && i<=m && j>=0 &&j<n;
    }
    long long func(int i, int j, vector<vector<int>>& matrix, vector<vector<long long>>& dp)
    {
        int m = matrix.size(), n = matrix[0].size();
        if(i==m)
            return 0;
        if(dp[i][j]!=LLONG_MIN)    return dp[i][j];
        long long l = check(i+1,j-1,m,n)?func(i+1,j-1,matrix,dp):INT_MAX;
        long long mi = check(i+1,j,m,n)?func(i+1,j,matrix,dp):INT_MAX;
        long long r = check(i+1,j+1,m,n)?func(i+1,j+1,matrix,dp):INT_MAX;
        return dp[i][j]=matrix[i][j] + min(l,min(mi,r));
    }
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int m = matrix.size();
        int n = matrix[0].size();
        long long ans = LLONG_MAX;
        vector<vector<long long>> dp(m,vector<long long>(n,LLONG_MIN));
        for(int i=0;i<n;i++)
        {
            long long x = func(0,i,matrix,dp);
            ans = ans<x?ans:x;
        }
        return (int)ans;
    }
};
