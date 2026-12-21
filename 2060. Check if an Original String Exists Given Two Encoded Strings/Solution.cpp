class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n = s1.size(), m = s2.size();
        vector<vector<unordered_set<int>>> dp(n + 1, vector<unordered_set<int>>(m + 1));
        dp[0][0].insert(0); // dp[i][j] 代表讀到 s1 第 i 格、 s2 第 j 格

        for(int i=0; i<=n; i++)
        {
            for(int j=0; j<=m; j++)
            {
                for(const int& d : dp[i][j]) // d > 0: s1 的數字自由度大； d < 0: s2 的數字自由度大。
                {
                    if(i<n && isdigit(s1[i]))
                    {
                        int num = 0;
                        for(int k=i; k<n && isdigit(s1[k]); k++)
                        {
                            num = num * 10 + (s1[k] - '0');
                            dp[k + 1][j].insert(d + num);
                        }
                    }
                    else if(j<m && isdigit(s2[j]))
                    {
                        int num = 0;
                        for(int k=j; k<m && isdigit(s2[k]); k++)
                        {
                            num = num * 10 + (s2[k] - '0');
                            dp[i][k + 1].insert(d - num);
                        }
                    }
                    else if(d > 0)
                    {
                        if(j < m)
                            dp[i][j + 1].insert(d - 1);
                    }
                    else if(d < 0)
                    {
                        if(i < n)
                            dp[i + 1][j].insert(d + 1);
                    }
                    else
                    {
                        if(i < n && j < m && s1[i] == s2[j])
                            dp[i + 1][j + 1].insert(0);
                    }
                }
            }
        }
        
        return dp[n][m].count(0);
    }
};