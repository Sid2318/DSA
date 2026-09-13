#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Solution {
private:
    void display(vector<vector<int>>& grid) {
        int nr = grid.size();
        int nc = grid[0].size();
        for (int i = 0; i < nr; i++) {
            for (int j = 0; j < nc; j++) {
                cout << grid[i][j] << ", ";
            }
            cout << endl;
        }
        cout << endl;
    }
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int nr = grid.size();
        int nc = grid[0].size();

        queue<pair<pair<int, int>, int>> q;
        // ((r,c),t)
        vector<vector<int>> visited(nr, vector<int>(nc, 0));

        // see all the rotten oranges at t = 0
        for (int i = 0; i < nr; i++) {
            for (int j = 0; j < nc; j++) {
                if (grid[i][j] == 2) {
                    q.push({{i, j}, 0});
                    visited[i][j] = 1;
                } else {
                    visited[i][j] = 0;
                }
            }
        }

        int tm = 0;
        int drow[] = {-1, 0, +1, 0};
        int dcol[] = {0, 1, 0, -1};

        // after t = 0
        while (!q.empty()) {
            int r = q.front().first.first;
            int c = q.front().first.second;
            int t = q.front().second;

            tm = max(t, tm);
            q.pop();

            for (int i = 0; i < 4; i++) {
                int nrow = r + drow[i];
                int ncol = c + dcol[i];
                if (nrow >= 0 && nrow < nr && ncol >= 0 && ncol < nc &&
                    !visited[nrow][ncol] && grid[nrow][ncol] == 1) {
                    grid[nrow][ncol] = 2;
                    visited[nrow][ncol] = 1;
                    q.push({{nrow, ncol}, t + 1});
                }
            }
            cout << t << endl;
            display(grid);
        }

        // check if not visited and is 1
        for (int i = 0; i < nr; i++) {
            for (int j = 0; j < nc; j++) {
                if (grid[i][j] == 1 && !visited[i][j]) {
                    return -1;
                }
            }
        }

        return tm;
    }
};

int main() {
    Solution sol;
    vector<vector<int>> grid = {
        {2, 1, 1},
        {1, 1, 0},
        {0, 1, 1}
    };

    int result = sol.orangesRotting(grid);
    cout << "Minimum time required to rot all oranges: " << result << endl;
    return 0;
}
