class Solution {
public:
    long long appealSum(string s) {
        int n = s.size();
        long long res = 0;
        vector<vector<int>> table(26, vector<int>());
        for(int i=0; i<n; i++)
            table[s[i] - 'a'].push_back(i);
        for(auto& t : table)
        {
            int m = t.size();
            if(!m)
                continue;
            for(int j=0; j<m; j++)
            {
                int pIdx = !j ? -1 : t[j - 1];
                res += (long long)(t[j] - pIdx) * (n - t[j]);
            }
        }

        return res;
    }
};