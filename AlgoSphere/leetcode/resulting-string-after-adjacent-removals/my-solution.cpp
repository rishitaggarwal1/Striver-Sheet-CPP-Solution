// Resulting String After Adjacent Removals (LeetCode, Medium)
// https://leetcode.com/problems/resulting-string-after-adjacent-removals/
// My accepted solution · 2026-12-05

class Solution {
public:
    string resultingString(string s) {
        int n = s.length();
        stack<char> st;
        for(int i=0;i<n;i++)
        {
            if(!st.empty())
            {
                int x = (abs(st.top()-s[i]));
                if(x==1 || x==25)
                {
                    st.pop();
                }
                else
                {
                    st.push(s[i]);
                }
            }
            else
            {
                st.push(s[i]);
            }
        }
        string ans = "";
        while(!st.empty())
        {
            ans.push_back(st.top());
            st.pop();
        }
        reverse(ans.begin(),ans.end());
        return ans;
    }
};
