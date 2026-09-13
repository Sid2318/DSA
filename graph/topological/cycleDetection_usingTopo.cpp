#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    bool dfs(int node, vector<int>& state, vector<vector<int>>& adj) {
        state[node] = 1; // visiting

        for (auto neighbor : adj[node]) {
            if (state[neighbor] == 1) return true;  // back edge → cycle
            if (state[neighbor] == 0 && dfs(neighbor, state, adj)) 
                return true;
        }

        state[node] = 2; // fully visited
        return false;
    }
    // neighbor with state == 1 → cycle found (back edge).

    bool bfs(vector<vector<int>>& adj, int numCourses){
        vector<int> indegree(numCourses,0);
        for(int i=0;i<numCourses;i++){
            for(int n: adj[i]){
                indegree[n]++;
            }
        }

        queue<int> q;
        for(int i=0;i<numCourses;i++){
            if(indegree[i] == 0){
                q.push(i);
            }
        }

        vector<int> topo;
        while(!q.empty()){
            int node = q.front();
            q.pop();
            topo.push_back(node);

            for(int n: adj[node]){
                indegree[n]--;
                if(indegree[n] == 0){
                    q.push(n);
                }
            }
        }

        return topo.size() == numCourses;
        // topo.size() = 0 != numCourses → cycle exists → cannot finish.
    }
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        for (auto& p : prerequisites) {
            int u = p[0]; // course
            int v = p[1]; // prerequisite
            adj[v].push_back(u);
        }

        // ---- DFS VERSION ----
        // vector<int> state(numCourses, 0); // 0=unvisited,1=visiting,2=visited
        // for (int i = 0; i < numCourses; i++) {
        //     if (state[i] == 0) {
        //         if (dfs(i, state, adj)) return false; // cycle → cannot finish
        //     }
        // }
        // return true; // no cycle

        // ---- BFS VERSION ----
        return bfs(adj,numCourses);
    }
};

int main() {
    Solution sol;

    // Test Case 1: Simple linear order (no cycle)
    int numCourses1 = 4;
    vector<vector<int>> prereq1 = {{1,0}, {2,1}, {3,2}};
    cout << "Test 1: " 
         << (sol.canFinish(numCourses1, prereq1) ? "Can finish" : "Cannot finish") 
         << endl;

    // Test Case 2: Cycle exists (0 -> 1 -> 0)
    int numCourses2 = 2;
    vector<vector<int>> prereq2 = {{1,0}, {0,1}};
    cout << "Test 2: " 
         << (sol.canFinish(numCourses2, prereq2) ? "Can finish" : "Cannot finish") 
         << endl;

    // Test Case 3: Multiple independent courses
    int numCourses3 = 5;
    vector<vector<int>> prereq3 = {{1,0}, {2,0}, {3,1}, {4,2}};
    cout << "Test 3: " 
         << (sol.canFinish(numCourses3, prereq3) ? "Can finish" : "Cannot finish") 
         << endl;

    // Test Case 4: Self-loop (cycle)
    int numCourses4 = 3;
    vector<vector<int>> prereq4 = {{0,0}};
    cout << "Test 4: " 
         << (sol.canFinish(numCourses4, prereq4) ? "Can finish" : "Cannot finish") 
         << endl;

    return 0;
}
