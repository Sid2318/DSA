// 👉 It works even when there are negative weights (unlike Dijkstra).
// 👉 If there’s a negative weight cycle, Bellman-Ford can detect it.

//Works only in directed graph.. so when graph is not directed then make it directed

#include <bits/stdc++.h>
using namespace std;

// Bellman-Ford Algorithm
void bellmanFord(int V, int E, vector<vector<int>>& edges, int src) {
    // Step 1: Initialize distance array with "infinity"
    vector<int> dist(V, INT_MAX);
    dist[src] = 0; // Distance to source is 0

    // Step 2: Relax all edges (V-1) times
    for (int i = 0; i < V - 1; i++) {
        for (int j = 0; j < E; j++) {
            int u = edges[j][0]; // from node
            int v = edges[j][1]; // to node
            int w = edges[j][2]; // weight

            // If u is reachable and path through u is shorter → update
            if (dist[u] != INT_MAX && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }

    // Step 3: Check for negative weight cycles
    for (int j = 0; j < E; j++) {
        int u = edges[j][0];
        int v = edges[j][1];
        int w = edges[j][2];

        if (dist[u] != INT_MAX && dist[u] + w < dist[v]) {
            cout << "Graph contains negative weight cycle!\n";
            return;
        }
    }

    // Step 4: Print shortest distances
    cout << "Vertex\tDistance from Source\n";
    for (int i = 0; i < V; i++) {
        cout << i << "\t\t" << dist[i] << "\n";
    }
}

int main() {
    // Example graph
    int V = 5; // number of vertices
    int E = 8; // number of edges

    // Each edge is stored as {u, v, w}
    vector<vector<int>> edges = {
        {0, 1, -1},
        {0, 2, 4},
        {1, 2, 3},
        {1, 3, 2},
        {1, 4, 2},
        {3, 2, 5},
        {3, 1, 1},
        {4, 3, -3}
    };

    int src = 0; // starting node
    bellmanFord(V, E, edges, src);

    return 0;
}
