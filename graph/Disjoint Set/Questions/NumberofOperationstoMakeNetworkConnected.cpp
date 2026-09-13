#include <bits/stdc++.h>
using namespace std;

class DisJointSet{
public:
    vector<int> parent;
    vector<int> rank;
    vector<int> size;

    DisJointSet(int n){
        rank.resize(n+1,1);
        size.resize(n+1,0);
        parent.resize(n+1);

        //self parent
        for(int i=0;i<=n;i++){
            parent[i] = i;
        }
    }

    int findParent(int node){
        if(parent[node] == node){
            return node;
        }
        //compression
        return parent[node] = findParent(parent[node]);
    }

    void unionByRank(int u,int v){
        int pu = findParent(u);
        int pv = findParent(v);

        if(pu == pv){
            return;
        }

        if(rank[pu] > rank[pv]){
            parent[pv] = pu;
        }
        else if(rank[pu] < rank[pv]){
            parent[pu] = pv;
        }
        else{
            parent[pu] = pv;
            rank[pv]++;
        }
    }

    void unionBySize(int u,int v){
        int pu = findParent(u);
        int pv = findParent(v);

        if(pu == pv){
            return;
        }

        if(size[pu] > size[pv]){
            parent[pv] = pu;
            size[pu] += size[pv];
        }
        else{
            parent[pu] = pv;
            size[pv] += size[pu];
        }
    }
};

class Solution {
public:
    int makeConnected(int n, vector<vector<int>>& connections) {
        int extraEdges =0; //previously connected so no neeed
        int components =0; //these are components who are not connected and whose parent of top is him itself

        DisJointSet ds(n);
        for(int i=0;i<connections.size();i++){
            int u = connections[i][0];
            int v = connections[i][1];

            if(ds.findParent(u) == ds.findParent(v)){ //already connected
                extraEdges++;
            }
            else{
                ds.unionByRank(u,v);
            }
        }

        //after this lets see who are self parents
        for(int i=0;i<n;i++){
            if(ds.parent[i] == i){
                components++;
            }
        }

        //n vertices need n-1 edges to connect

        if((components-1) <= extraEdges){
            return (components-1);
        }
        return -1;

    }
};

int main() {
    Solution sol;

    // 🧩 Sample Input
    int n = 6;  // Number of computers (0 to 5)
    vector<vector<int>> connections = {
        {0, 1}, {0, 2}, {0, 3}, {1, 2}
    };

    /*
       🖧 Graph visualization:
          0
         /|\
        1 2 3     4   5  (4 and 5 are disconnected)
        (Extra edge between 1 and 2)

       -> We have one extra edge (1-2)
       -> Components: {0,1,2,3}, {4}, {5}
       -> Need 2 more connections to connect all
       -> We have 1 extra edge, so answer = -1 (not enough)
    */

    cout << "Minimum operations to connect all computers: "
         << sol.makeConnected(n, connections) << endl;

    return 0;
}
