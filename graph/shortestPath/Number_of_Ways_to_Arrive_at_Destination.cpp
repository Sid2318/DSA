#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    int countPaths(int n, vector<vector<int>> &roads)
    {
        int src = 0;
        int mod = (int)(1e9 + 7);
        int dest = n - 1;

        vector<vector<pair<int, int>>> adj(n);
        for (int i = 0; i < roads.size(); i++)
        {
            int u = roads[i][0];
            int v = roads[i][1];
            int t = roads[i][2];

            adj[u].push_back({v, t});
            adj[v].push_back({u, t});
        }

        // djikstra

        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
        vector<long long> dist(n, LLONG_MAX), ways(n, 0);

        dist[0] = 0;
        ways[0] = 1;
        pq.push({0, 0});
        // timr,to

        while (!pq.empty())
        {
            auto [dis, node] = pq.top();
            pq.pop();

            if (dis > dist[node])
                continue;

            for (auto it : adj[node])
            {
                int adjNode = it.first;
                int d = it.second;

                // first time we are coming
                if (dist[node] + d < dist[adjNode])
                {
                    dist[adjNode] = dist[node] + d;
                    pq.push({dist[adjNode], adjNode});
                    ways[adjNode] = ways[node];
                }
                else if (dist[node] + d == dist[adjNode])
                {
                    // when we came with same time from other route
                    ways[adjNode] = (ways[adjNode] + ways[node]) % mod;
                }
            }
        }
        return ways[n - 1] % mod;
    }
};

int main()
{
    Solution sol;

    int n = 7;
    vector<vector<int>> roads = {
        {0, 6, 7},
        {0, 1, 2},
        {1, 2, 3},
        {1, 3, 3},
        {6, 3, 3},
        {3, 5, 1},
        {6, 5, 1},
        {2, 5, 1},
        {0, 4, 5},
        {4, 6, 2}};

    cout << sol.countPaths(n, roads) << endl;
    return 0;
}
