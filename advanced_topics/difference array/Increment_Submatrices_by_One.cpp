#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> rangeAddQueries(int n, vector<vector<int>>& queries) {
        vector<vector<int>> diff(n+1, vector<int>(n+1,0));

        // Apply 2D difference array operations
        for(auto q : queries){
            int r1 = q[0];
            int c1 = q[1];
            int r2 = q[2];
            int c2 = q[3];

            diff[r1][c1] += 1;
            diff[r2+1][c1] -= 1;
            diff[r2+1][c2+1] += 1;
            diff[r1][c2+1] -= 1;
        }

        // Build final result using 2D prefix sum
        vector<vector<int>> ans(n, vector<int>(n,0));

        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                int left = (j > 0 ? ans[i][j-1] : 0);
                int up   = (i > 0 ? ans[i-1][j] : 0);
                int common = (i > 0 && j > 0 ? ans[i-1][j-1] : 0);

                ans[i][j] = diff[i][j] + left + up - common;
            }
        }

        return ans;
    }
};

int main() {
    Solution sol;

    // -------- READY-MADE INPUT --------
    int n = 5;
    vector<vector<int>> queries = {
        {1, 1, 3, 3},
        {0, 0, 1, 1},
        {2, 2, 4, 4}
    };
    // ----------------------------------

    vector<vector<int>> result = sol.rangeAddQueries(n, queries);

    // Print output matrix
    cout << "Final Matrix:\n";
    for (auto &row : result) {
        for (auto &val : row) {
            cout << val << " ";
        }
        cout << "\n";
    }

    return 0;
}
