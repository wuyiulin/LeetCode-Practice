#include <vector>
#include <queue>
using namespace std;
class Solution {
private:
vector<int> topoSort(int k, vector<vector<int>>& adj, vector<int>& indeg)
{
    queue<int> q;
    for (int i = 0; i < k; i++)
        if (indeg[i] == 0) 
            q.push(i);

    vector<int> order;
    while (!q.empty())
    {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u])
            if (--indeg[v] == 0) 
                q.push(v);
    }
    if ((int)order.size() != k) 
        return {};   // 有環
    
    return order;
}
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        for(auto& g : group)
            if(g == -1)
                g = m++;
        vector<vector<int>> gmap(m, vector<int>());
        vector<vector<int>> imap(n, vector<int>());
        vector<int> gIn(m, 0), iIn(n, 0);
        for(int i=0; i<n; i++)
        {
            for(auto& before : beforeItems[i])
            {
                iIn[i]++;
                imap[before].push_back(i);
                if(group[before] != group[i])
                {
                    gmap[group[before]].push_back(group[i]);
                    gIn[group[i]]++;
                }
            }
        }
        vector<int> gsort = topoSort(m, gmap, gIn);
        vector<int> isort = topoSort(n, imap, iIn);
        if (gsort.empty() || isort.empty()) 
            return {};
        vector<vector<int>> bucket(m);
        for (int i : isort)
            bucket[group[i]].push_back(i);

        vector<int> res;
        for (int g : gsort)
            for (int i : bucket[g])
                res.push_back(i);

        return res;
    }
};
