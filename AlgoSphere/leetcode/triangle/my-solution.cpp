// Triangle (LeetCode, Medium)
// https://leetcode.com/problems/triangle/
// My accepted solution · 2026-12-07

class Solution {
public:
    long long func(int i, int j, vector<vector<int>>& triangle, vector<vector<long long>>& dp)
    {
        int m = triangle.size();
        if(i==m)    return 0;
        if(dp[i][j]!=LLONG_MIN)    return dp[i][j];
        int n = triangle[i].size();
        long long l = func(i+1,j,triangle,dp);
        long long r = j<n?func(i+1,j+1,triangle,dp):LLONG_MAX;
        return dp[i][j]=triangle[i][j] + min(l,r);
    }
    int minimumTotal(vector<vector<int>>& triangle) {
        int m = triangle.size();
        int n = triangle[m-1].size();;
        vector<vector<long long>> dp(m,vector<long long>(n,LLONG_MIN));
        func(0,0,triangle,dp);
        return dp[0][0];
    }
};
