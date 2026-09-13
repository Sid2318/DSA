// // Only in directed Acyclic graph (DAG)

// DFS-based Topological Sort:
// Adds nodes to a stack after visiting all their descendants.
// Result is the reverse of postorder DFS traversal.
// Depends on the order of DFS traversal.

// BFS-based (Kahn's Algorithm):
// Uses in-degree and a queue.
// Picks nodes with in-degree = 0.
// Depends on the order in which nodes are inserted into the queue.

#include <iostream>
#include <vector>
#include <stack>
using namespace std;

void dfs(int node, vector<vector<int>>& adj, vector<bool>& visited, stack<int>& st) {
    visited[node] = true;

    for (int neighbor : adj[node]) {
        if (!visited[neighbor]) {
            dfs(neighbor, adj, visited, st);
        }
    }

    st.push(node);
}

vector<int> topoSortDFS(int V, vector<vector<int>>& adj) {
    vector<bool> visited(V, false);
    stack<int> st;
    
    for (int i = 0; i < V; i++) {
        if (!visited[i]) {
            dfs(i, adj, visited, st);
        }
    }

    vector<int> topo;
    while (!st.empty()) {
        topo.push_back(st.top());
        st.pop();
    }
    return topo;
}

int main() {
    int V = 6;
    vector<vector<int>> adj(V);

    // Example DAG:
    adj[5].push_back(2);
    adj[5].push_back(0);
    adj[4].push_back(0);
    adj[4].push_back(1);
    adj[2].push_back(3);
    adj[3].push_back(1);

    vector<int> result = topoSortDFS(V, adj);

    cout << "Topological Sort (DFS): ";
    for (int node : result) {
        cout << node << " ";
    }
    cout << endl;

    return 0;
}
