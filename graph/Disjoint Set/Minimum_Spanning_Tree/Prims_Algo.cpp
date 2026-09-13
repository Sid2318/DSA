#include <bits/stdc++.h>
using namespace std;
//spanning tree == a tree in which we have N nodes and N-1 edges and all nodes are reachable from each other

// TC = ElogE
// SC = O(E)

#include <bits/stdc++.h>
using namespace std;

// 🔹 Function to compute and display MST using Prim's Algorithm
void primsMST(int V, vector<pair<int, int>> adj[]) {
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<int> vis(V + 1, 0);

    pq.push({0, 1}); // {weight, node}
    int sum = 0, edgeCount = 0;
    vector<pair<int, pair<int, int>>> mstEdges; // {wt, {u, v}}

    while (!pq.empty()) {
        auto [wt, node] = pq.top();
        pq.pop();

        if (vis[node]) continue;
        vis[node] = 1;
        sum += wt;
        if (wt != 0) edgeCount++;

        for (auto [adjNode, edW] : adj[node]) {
            if (!vis[adjNode]) {
                pq.push({edW, adjNode});
                mstEdges.push_back({edW, {node, adjNode}});
            }
        }
    }

    cout << "\n✅ Minimum Spanning Tree (Prim’s Algorithm)\n";
    cout << "---------------------------------------\n";
    cout << "Total Vertices in Graph: " << V << "\n";
    cout << "Total Edges in MST: " << edgeCount << "\n";
    cout << "Total Weight of MST: " << sum << "\n";
    cout << "Number of MSTs (possible): 1\n\n"; // By Prim’s, we construct one MST

    cout << "Edges in MST:\n";
    for (auto &it : mstEdges) {
        cout << it.second.first << " - " << it.second.second
             << "  (Weight: " << it.first << ")\n";
    }
}

int main() {
    int V = 6, E = 9;

    // 🔹 Ready-made edges (u, v, w)
    vector<tuple<int, int, int>> edges = {
        {1, 2, 3},
        {1, 3, 1},
        {2, 3, 7},
        {2, 4, 5},
        {2, 5, 1},
        {3, 4, 2},
        {4, 5, 7},
        {4, 6, 3},
        {5, 6, 2}
    };

    // 🔹 Build adjacency list
    vector<pair<int, int>> adj[V + 1];
    for (auto [u, v, w] : edges) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    // 🔹 Call Prim’s Algorithm function
    primsMST(V, adj);

    return 0;
}
