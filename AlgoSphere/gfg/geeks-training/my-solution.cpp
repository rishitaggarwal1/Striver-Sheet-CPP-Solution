// Geek's Training (GeeksforGeeks, Medium)
// https://www.geeksforgeeks.org/problems/geeks-training/1
// My accepted solution · 2026-12-03 · runtime 0.87 s

class Solution {
  public:
    int func(vector<vector<int>>& mat, int i, int j, vector<vector<int>>& dp)
    {
        if(i==mat.size())
            return 0;
        int x=-1,y=-1,z=-1;
        if(dp[i][j]!=-1)    return dp[i][j];
        if(j==-1)
        {
            x = mat[i][0] + func(mat,i+1,0,dp);
            y = mat[i][1] + func(mat,i+1,1,dp);
            z = mat[i][2] + func(mat,i+1,2,dp);
        }
        else if(j==0)
        {
            y = mat[i][1] + func(mat,i+1,1,dp);
            z = mat[i][2] + func(mat,i+1,2,dp);
        }
        else if(j==1)
        {
            x = mat[i][0] + func(mat,i+1,0,dp);
            z = mat[i][2] + func(mat,i+1,2,dp);
        }
        else
        {
            x = mat[i][0] + func(mat,i+1,0,dp);
            y = mat[i][1] + func(mat,i+1,1,dp);
        }
        x = max(x,y);
        x=max(x,z);
        return dp[i][j]=x;
    }
    int maximumPoints(vector<vector<int>>& mat) {
        // code here
        int n = mat.size();
        vector<vector<int>> v(n+1,vector<int>(3));
        v[0][0] = mat[0][0];
        v[0][1] = mat[0][1];
        v[0][2] = mat[0][2];
        for(int i=1;i<n;i++)
        {
            v[i][0] = mat[i][0] + max(v[i-1][1],v[i-1][2]);
            v[i][1] = mat[i][1] + max(v[i-1][0],v[i-1][2]);
            v[i][2] = mat[i][2] + max(v[i-1][0],v[i-1][1]);
        }
        int m = max(v[n-1][0],v[n-1][1]);
        m = max(m,v[n-1][2]);
        return m;
    }
};
