#include <bits/stdc++.h>
using namespace std;
class DSU{
public:
    vector<int> parent;
    vector<int> rank;

    DSU(int n){
        parent.resize(n+1);
        rank.resize(n+1,1);

        for(int i=0;i<n;i++){
            parent[i] =i;
        }
    }

    int findParent(int node){
        if(parent[node] == node){
            return node;
        }

        return parent[node] = findParent(parent[node]); // path compression
    }

    void unionByRank(int u, int v){
        int pv = findParent(u);
        int pu = findParent(v);

        if(pv == pu){
            return;
        }

        if(rank[pv] > rank[pu]){
            parent[pu] = pv;
        }
        else if(rank[pu] > rank[pv]){
            parent[pv]= pu;
        }
        else{
            parent[pu] = pv;
            rank[pv]++;
        }
    }
};

class Solution {
public:
    vector<int> processQueries(int c, vector<vector<int>>& connections, vector<vector<int>>& queries) {
        vector<int> ans;
        unordered_map<int,set<int>> group;

        DSU ds(c);

        for(auto links : connections){
            ds.unionByRank(links[0],links[1]);
        }

        //create groups
        for(int i=1;i <= c;i++){
            int root = ds.findParent(i);
            group[root].insert(i);
        }

        //process queries
        for(int i=0;i<queries.size();i++){
            int rule = queries[i][0];
            int x = queries[i][1];
            int root = ds.findParent(x);
            auto& comp = group[root];

            if(rule == 2){
                comp.erase(x);
            }
            else{
                if(comp.empty()){
                    ans.push_back(-1);
                }
                else if(comp.find(x) != comp.end()){
                    ans.push_back(x);
                }
                else{
                    ans.push_back(*comp.begin());
                }
            }
        }

        return ans;
    }
};

int main(){
    int c = 5;

    vector<vector<int>> connections = {
        {1,2},{2,3},{3,4},{4,5}
    };

    vector<vector<int>> queries = {
        {1,3},
        {2,1},
        {1,1},
        {2,2},
        {1,2}
    };

    Solution sol;
    vector<int> result = sol.processQueries(c, connections, queries);

    // Print result
    for(int x : result){
        cout << x << " ";
    }
    cout << endl;

    return 0;
}

