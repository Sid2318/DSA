//this is when u have to find number of links
#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    void dfs(int node, unordered_map<int, vector<int>>& graph, vector<int>& visited) {
        visited[node] = 1;
        for (int adj : graph[node]) {
            if (!visited[adj]) {
                dfs(adj, graph, visited);
            }
        }
    }

public:
    int removeStones(vector<vector<int>>& stones) {
        int n = stones.size();
        unordered_map<int, vector<int>> graph;

        // Build adjacency list
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (stones[i][0] == stones[j][0] || stones[i][1] == stones[j][1]) {
                    graph[i].push_back(j);
                    graph[j].push_back(i);
                }
            }
        }

        vector<int> visited(n, 0);
        int components = 0;

        // Count connected components
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                components++;
                dfs(i, graph, visited);
            }
        }

        return n - components;  // Maximum stones removable
    }
};

int main() {
    Solution sol;

    // Example input
    vector<vector<int>> stones = {
        {0,0}, {0,1}, {1,0}, {1,2}, {2,1}, {2,2}
    };

    cout << "Maximum stones that can be removed: " 
         << sol.removeStones(stones) << endl;

    return 0;
}
