#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    void unionBySize(int u, int v, vector<int>& size, vector<int>& parent) {
        int par_u = findParent(u, parent);
        int par_v = findParent(v, parent);

        if (par_u == par_v) {
            return;
        }

        if (size[par_u] > size[par_v]) {
            parent[par_v] = par_u ;
            size[par_u] += size[par_v];
        } else {
            parent[par_u] = par_v;
             size[par_v] += size[par_u];
        }
    }

    int findParent(int node, vector<int>& parent) {
        if (parent[node] == node) {
            return node;
        }

        // Path Compression
        return parent[node] = findParent(parent[node], parent);
    }

    // Create a separate DSU id for each cell
    int getIndex(int r, int c, int m) { return (r * m) + c; }

public:
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();

                    // x = n;
                    // y = n + y +1
                    // total = 2n + 1

        vector<int> size(m * n, 1);
        vector<int> parent(m * n);

        for (int i = 0; i < n*m; i++) {
            parent[i] = i;
        }

        vector<int> dr = {-1, 0, 1, 0};
        vector<int> dc = {0, 1, 0, -1};

        int maxIsland = 0;
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < m; c++) {
                if (grid[r][c] == 1) {
                    int idx = getIndex(r, c, m);
                    for (int k = 0; k < 4; k++) {
                        int nc = c + dc[k];
                        int nr = r + dr[k];
                        if (nc < m && nc >= 0 && nr < n && nr >= 0 &&
                            grid[nr][nc] == 1) {
                            int idx2 = getIndex(nr, nc, m);
                            unionBySize(idx, idx2, size, parent);
                        }
                    }
                }
            }
        }

        for(int r =0;r<n;r++){
            for(int c =0;c<m;c++){
                if(grid[r][c] == 1){
                    int root = findParent(getIndex(r,c,m),parent);
                    maxIsland = max(maxIsland,size[root]);
                }
            }
        }

        return maxIsland;
    }
};

int main() {
    Solution sol;
    vector<vector<int>> grid = {
        {0,0,1,0,0,0,0,1,0,0,0,0,0},
        {0,0,0,0,0,0,0,1,1,1,0,0,0},
        {0,1,1,0,1,0,0,0,0,0,0,0,0},
        {0,1,0,0,1,1,0,0,1,0,1,0,0},
        {0,1,0,0,1,1,0,0,1,1,1,0,0},
        {0,0,0,0,0,0,0,0,0,0,1,0,0},
        {0,0,0,0,0,0,0,1,1,1,0,0,0},
        {0,0,0,0,0,0,0,1,1,0,0,0,0}
    };
    cout << sol.maxAreaOfIsland(grid) << endl; // Expected: 6
    return 0;
}