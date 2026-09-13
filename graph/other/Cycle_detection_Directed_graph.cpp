#include <iostream>
#include <vector>
#include <unordered_map>
#include <list>
#include <queue>
using namespace std;

// Kahn's Algorithm (Topological Sort) - Only for Directed Graph
bool isCyclicBFS(int n, unordered_map<int, list<int>>& adj) {
    vector<int> indegree(n, 0);
    for (int u = 0; u < n; u++) {
        for (int v : adj[u]) {
            indegree[v]++;
        }
    }

    queue<int> q;
    for (int i = 0; i < n; i++) {
        if (indegree[i] == 0)
            q.push(i);
    }

    int cnt = 0;
    while (!q.empty()) {
        int node = q.front();
        q.pop();
        cnt++;

        for (int neighbor : adj[node]) {
            indegree[neighbor]--;
            if (indegree[neighbor] == 0)
                q.push(neighbor);
        }
    }

    return cnt != n;  // If topological sort doesn't include all nodes -> cycle exists
}

// DFS with Path Visited Array
bool isCyclicDFS(int node, unordered_map<int, list<int>>& adj, vector<int>& vis, vector<int>& pathVis) {
    vis[node] = 1;
    pathVis[node] = 1;

    for (auto neighbor : adj[node]) {
        if (!vis[neighbor]) {
            if (isCyclicDFS(neighbor, adj, vis, pathVis))
                return true;
        } else if (pathVis[neighbor]) {
            return true; // back edge detected
        }
    }

    pathVis[node] = 0;
    return false;
}

bool cycleDetected(vector<vector<int>>& edges, int n, int m) {
    unordered_map<int, list<int>> adj;
    for (int i = 0; i < m; i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u].push_back(v);
    }

    vector<int> vis(n, 0);
    vector<int> pathVis(n, 0);

    for (int i = 0; i < n; i++) {
        if (!vis[i]) {
            if (isCyclicDFS(i, adj, vis, pathVis))
                return true;
        }
    }

    // To test Kahn's Algorithm (optional alternative check):
    // if (isCyclicBFS(n, adj)) return true;

    return false;
}

int main() {
    int n = 5; // number of nodes
    int m = 5; // number of edges

    // Directed graph edges (Directed cycle: 1 -> 2 -> 3 -> 4 -> 1)
    vector<vector<int>> edges = {
        {0, 1},
        {1, 2},
        {2, 3},
        {3, 4},
        {4, 1}  // This edge forms a cycle
    };

    if (cycleDetected(edges, n, m)) {
        cout << "Cycle is present in the graph." << endl;
    } else {
        cout << "No cycle found in the graph." << endl;
    }

    return 0;
}
