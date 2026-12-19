class Solution {
private:
    int helper(bool inverse, vector<vector<int>>& grid)
    {
        int m = grid.size(), n = grid[0].size(), left = 0, res = 0;
        vector<int> prev(n, 0), curr(n, 0);
        for(int i=0; i<m; i++)
        {
            int r = inverse ? m - 1 - i : i; 
            for(int j=0; j<n; j++)
            {
                if(!grid[r][j])
                {
                    left = 0;
                    curr[j] = 0;
                    continue;
                }
                left++;
                int diag = j > 0 ? prev[j - 1] : 0;
                curr[j] = min(diag + 1, (left + 1) / 2);
                res += (curr[j] - 1);
            }
            swap(prev, curr);
            left = 0;
        }

        return res;
    }
public:
    int countPyramids(vector<vector<int>>& grid) {
        return helper(false, grid) + helper(true, grid);
    }
};