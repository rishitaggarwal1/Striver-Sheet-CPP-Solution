// Count Subsets with Sum (GeeksforGeeks, Medium)
// https://www.geeksforgeeks.org/problems/perfect-sum-problem5633/1
// My accepted solution · 2026-12-01 · runtime 0.02 s

class Solution {
  public:
    int ans = 0;
    void func(vector<int>& arr, int sum, int n, int t)
    {
        if(t==sum)
        {
            ans++;
            return;
        }
        if(n<0 || t>sum)
            return;
        func(arr,sum,n-1,t+arr[n]);
        func(arr,sum,n-1,t);
        return;
    }
    int perfectSum(vector<int>& arr, int sum) {
        // code here
        int n = arr.size();
        vector<vector<int>> v(n+1,vector<int>(sum+1,0));
        v[0][0]=1;
        for(int i=1;i<=n;i++)
        {
            for(int j=0;j<=sum;j++)
            {
                if(arr[i-1]<=j)
                {
                    v[i][j]=v[i-1][j] + v[i-1][j-arr[i-1]];
                }
                else
                {
                    v[i][j]=v[i-1][j];
                }
            }
        }
        return v[n][sum];
    }
};
