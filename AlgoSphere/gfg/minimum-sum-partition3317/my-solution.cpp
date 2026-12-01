// Partition Into 2 Subsets with Min Sum Diff (GeeksforGeeks, Hard)
// https://www.geeksforgeeks.org/problems/minimum-sum-partition3317/1
// My accepted solution · 2026-12-01 · runtime 1.83 s

class Solution {
  public:
    int minDifference(vector<int>& arr) {
        // code here
        int n = arr.size();
        int sum = 0;
        for(int i=0;i<n;i++)
        {
            sum+=arr[i];
        }
        vector<vector<bool>> v(n+1,vector<bool>(sum+1,false));
        for(int i=0;i<=n;i++)
        {
            v[i][0]=true;
        }
        for(int i=1;i<=n;i++)
        {
            for(int j=1;j<=sum;j++)
            {
                if(arr[i-1]<=j)
                {
                    v[i][j]=(v[i-1][j] || v[i-1][j-arr[i-1]]);
                }
                else
                {
                    v[i][j]=v[i-1][j];
                }
            }
        }
        for(int i=sum/2;i>=0;i--)
        {
            if(v[n][i]==true)
            {
                return (sum-2*i);
            }
        }
    }
};
