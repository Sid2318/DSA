#include <bits/stdc++.h>
using namespace std;

class DisJointSet {
public:
    vector<int> parent;
    vector<int> rank;
    vector<int> size;

    DisJointSet(int n) {
        rank.resize(n + 1, 1);
        size.resize(n + 1, 0);
        parent.resize(n + 1);

        // self parent
        for (int i = 0; i <= n; i++) {
            parent[i] = i;
        }
    }

    int findParent(int node) {
        if (parent[node] == node) {
            return node;
        }
        // compression
        return parent[node] = findParent(parent[node]);
    }

    void unionByRank(int u, int v) {
        int pu = findParent(u);
        int pv = findParent(v);

        if (pu == pv) {
            return;
        }

        if (rank[pu] > rank[pv]) {
            parent[pv] = pu;
        } else if (rank[pu] < rank[pv]) {
            parent[pu] = pv;
        } else {
            parent[pu] = pv;
            rank[pv]++;
        }
    }

    void unionBySize(int u, int v) {
        int pu = findParent(u);
        int pv = findParent(v);

        if (pu == pv) {
            return;
        }

        if (size[pu] > size[pv]) {
            parent[pv] = pu;
            size[pu] += size[pv];
        } else {
            parent[pu] = pv;
            size[pv] += size[pu];
        }
    }
};

class Solution {
public:
    int removeStones(vector<vector<int>>& stones) {
        // lets take rows as node with index (0 - maxRows)
        // columsn as node with index( maxRow+1 - maxRow+ maxColumn)

        int row = 0;
        int col = 0;
        for (auto st : stones) {
            int u = st[0];
            int v = st[1];
            row = max(row, u);
            col = max(col, v);
        }

        DisJointSet ds(row + col + 1);
        // CONNECT ALL ROWS AND COLUMNS
        set<int> s;
        for (auto st : stones) {
            int u = st[0];
            int v = st[1];
            v += row + 1; // index of column node
            ds.unionBySize(u, v);
            s.insert(u);
            s.insert(v);
        }

        // which components are as self parent
        int cnt =0;
        for (auto it = s.begin(); it != s.end(); ++it) {
            if(ds.findParent(*it) == *it){
                cnt++;
            }
        }

        return stones.size() - cnt;
    }
};

int main() {
    Solution sol;

    // 🧩 Ready-made test input
    vector<vector<int>> stones = {
        {0, 0},
        {0, 1},
        {1, 0},
        {1, 2},
        {2, 1},
        {2, 2}
    };

    /*
        💡 Visual Representation:
          (0,0) (0,1)
          (1,0)     (1,2)
               (2,1) (2,2)

        -> All are connected by rows/columns.
        -> We can remove 5 stones, leaving 1.
    */

    cout << "Maximum stones that can be removed: "
         << sol.removeStones(stones) << endl;

    return 0;
}
