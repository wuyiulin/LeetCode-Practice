class Solution {
using LL = long long;
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        LL pn[n + 1], pc[n + 1];
        fill(pn, pn + n + 1, 0);
        fill(pc, pc + n + 1, 0);
        for(int i=0; i<n; i++)
        {
            pn[i + 1] = pn[i] + nums[i];
            pc[i + 1] = pc[i] + cost[i];
        }
        LL dp[n + 1];
        fill(dp, dp + n + 1, LLONG_MAX);
        dp[0] = 0;
        for(int i=1; i<=n; i++)
        {
            for(int j=0; j<i; j++)
            {
                dp[i] = min(dp[i], dp[j] + pn[i] * (pc[i] - pc[j]) + (LL)k * (pc[n] - pc[j]));
            }
        }

        return dp[n];
    }
};