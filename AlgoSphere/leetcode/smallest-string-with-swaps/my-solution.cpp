// Smallest String With Swaps (LeetCode, Medium)
// https://leetcode.com/problems/smallest-string-with-swaps/
// My accepted solution · 2026-12-02

class Solution {
public:

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();
        vector<vector<int>> adj(n);
        for(int i=0;i<pairs.size();i++)
        {
            int x = pairs[i][0];
            int y = pairs[i][1];
            adj[x].push_back(y);
            adj[y].push_back(x);
        }
        vector<bool> vis(n,false);
        for(int i=0;i<n;i++)
        {
            if(vis[i])  continue;
            
            vis[i]=true;
            queue<int> q;
            q.push(i);
            string str="";
            str+=s[i];
            vector<int> ind;
            ind.push_back(i);
            while(!q.empty())
            {
                int x = q.front();
                q.pop();
                for(int j=0;j<adj[x].size();j++)
                {
                    if(vis[adj[x][j]]==false)
                    {
                        q.push(adj[x][j]);
                        vis[adj[x][j]]=true;
                        ind.push_back(adj[x][j]);
                        str+=s[adj[x][j]];
                    }
                }
            }
            sort(ind.begin(),ind.end());
            sort(str.begin(),str.end());
            for(int j=0;j<ind.size();j++)
            {
                s[ind[j]] = str[j];
            }
        }
        return s;
    }
};
