#include <bits/stdc++.h>
using namespace std;

// 👉 It is used to find the shortest path between all pairs of vertices in a weighted graph. (Multi Sourced Shortest path)
// 👉 Works even if there are negative weights (but no negative weight cycles).

class Solution {
public:
    void shortest_distance(int n,vector<vector<int>>& matrix) {

        // cost matrix
        vector<vector<int>> cost(n, vector<int>(n, INT_MAX));
        for (int i = 0; i < n; i++)
            cost[i][i] = 0;
            
        for (int i = 0; i < matrix.size(); i++) {
            int u = matrix[i][0];
            int v = matrix[i][1];
            int w = matrix[i][2];

            cost[u][v] = w;
            cost[v][u] = w;
        }

        // Floyd Marshal Algo
        for (int via = 0; via < n; via++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if(cost[i][via] == INT_MAX || cost[j][via] == INT_MAX){
                        continue;
                    }
                    cost[i][j] = min(cost[i][j], cost[i][via] + cost[j][via]);
                }
            }
        }

        // Step 3: Detect negative cycle
        bool hasNegativeCycle = false;
        for (int i = 0; i < n; i++) {
            if (cost[i][i] < 0) {
                hasNegativeCycle = true;
                break;
            }
        }

        if (hasNegativeCycle) {
            cout << "Graph contains a Negative Weight Cycle!\n";
        } else {
            // Step 4: If still INF, convert back to -1 (no path)
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (cost[i][j] == 1e9) {
                        cost[i][j] = -1;
                    }
                }
            }

            // Print Result
            cout << "Shortest distances between every pair of vertices:\n";
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    cout << cost[i][j] << "\t";
                }
                cout << "\n";
            }
        }
    }
};

int main() {
    // ✅ Ready-made Input Graph
    vector<vector<int>> matrix = {
        {0,1,2},
        {0,4,8},
        {1,2,3},
        {1,4,2},
        {2,3,1},
        {3,4,1}
    };

    Solution obj;
    obj.shortest_distance(5,matrix);

    return 0;
}
