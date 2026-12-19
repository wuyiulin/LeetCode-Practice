class Solution {
using ull = unsigned long long;
static constexpr ull MOD = (1ULL << 61) - 1;
vector<ull> pre, pw;
static ull mulmod(ull a, ull b)
{
    __uint128_t c = (__uint128_t) a * b;
    ull r = (ull)(c & MOD) + (ull)(c >> 61);
    r = (r & MOD) + (r >> 61);

    return r >= MOD ? r - MOD : r;
}
bool hasUnique(int n, int L)
{
    vector<ull> hs;
    hs.reserve(n - L + 1);
    for(int i=0; i+L<=n; i++)
    {
        ull h = pre[i + L] + MOD - mulmod(pre[i], pw[L]);
        if(h >= MOD)
            h -= MOD;
        hs.push_back(h);
    }
    sort(hs.begin(), hs.end());
    for(int i=0, m=hs.size(); i<m;)
    {
        int j = i;
        while (j < m && hs[j] == hs[i])
            j++;
        if(j - i == 1)
            return true;
        i = j;
    }
    return false;
}
public:
    int smallestUniqueSubarray(vector<int>& nums) {
        int n = nums.size();
        mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
        ull B = rng() % (MOD - 200000) + 100003;
        pre.assign(n + 1, 0);
        pw.assign(n + 1, 1);
        for(int i=0; i<n; i++)
        {
            pre[i + 1] = mulmod(pre[i], B) + (ull)nums[i] + 1;
            if(pre[i + 1] >= MOD) 
                pre[i + 1] -= MOD;
            pw[i + 1] = mulmod(pw[i], B);
        }

        int lo = 1, hi = n;
        while(lo < hi)
        {
            int mid = lo + (hi - lo) / 2;
            if(hasUnique(n, mid))
                hi = mid;
            else
                lo = mid + 1;
        }

        return lo;
    }
};
