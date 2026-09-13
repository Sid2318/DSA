#include <iostream>
#include <vector>
#include <unordered_map>
#include <list>
#include <queue>
using namespace std;

bool isCyclicBFS(int node, unordered_map<int,bool>& visited, unordered_map<int,list<int>>& adj) {
    unordered_map<int,int> parent;
    parent[node] = -1;
    visited[node] = true;

    queue<int> q;
    q.push(node);

    while(!q.empty()) {
        int front = q.front();
        q.pop();

        for(auto neighbor : adj[front]) {
            if(visited[neighbor] && neighbor != parent[front]) {
                return true;
            }
            else if(!visited[neighbor]) {
                q.push(neighbor);
                visited[neighbor] = true;
                parent[neighbor] = front;
            }
        }
    }
    return false;
}

bool isCyclicDFS(int node, int parent, unordered_map<int,bool>& visited, unordered_map<int,list<int>>& adj) {
    visited[node] = true;

    for(auto neighbor : adj[node]) {
        if(!visited[neighbor]) {
            if(isCyclicDFS(neighbor, node, visited, adj)) {
                return true;
            }
        }
        else if(neighbor != parent) {
            return true;
        }
    }

    return false;
}

bool cycleDetected(vector<vector<int>>& edges, int n, int m) {
    unordered_map<int,list<int>> adj;
    for(int i = 0; i < m; i++) {
        int u = edges[i][0];
        int v = edges[i][1];

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    unordered_map<int,bool> visited;
    for(int i = 0; i < n; i++) {
        if(!visited[i]) {
            // if(isCyclicBFS(i, visited, adj)) return true;
            if(isCyclicDFS(i, -1, visited, adj)) return true;
        }
    }

    return false;
}

int main() {
    int n = 5; // number of nodes
    int m = 5; // number of edges

    // Undirected graph edges
    vector<vector<int>> edges = {
        {0, 1},
        {1, 2},
        {2, 3},
        {3, 4},
        {4, 1}  // This edge forms a cycle
    };

    if(cycleDetected(edges, n, m)) {
        cout << "Cycle is present in the graph." << endl;
    } else {
        cout << "No cycle found in the graph." << endl;
    }

    return 0;
}
