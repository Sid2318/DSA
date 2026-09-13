#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Solution {
private:
    void display(vector<vector<int>> mat){
        cout << "Display:" << endl;
        int n = mat.size();
        int m = mat[0].size();
        for(int i = 0; i < n; i++){
            for(int j = 0; j < m; j++){
                cout << mat[i][j] << " ";
            }
            cout << endl;
        }
        cout << endl;
    }
public:
    int numEnclaves(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();

        vector<vector<int>> visited(n, vector<int>(m,0));
        queue<pair<int,int>> q;

        // boundary rows
        for(int i = 0; i < n; i++){
            if(grid[i][0] == 1){
                grid[i][0] = 0;
                q.push({i, 0});
            }
            if(grid[i][m - 1] == 1){
                grid[i][m - 1] = 0;
                q.push({i, m - 1});
            }
        }

        // boundary cols
        for(int i = 0; i < m; i++){
            if(grid[0][i] == 1){
                grid[0][i] = 0;
                q.push({0, i});
            }
            if(grid[n - 1][i] == 1){
                grid[n - 1][i] = 0;
                q.push({n - 1, i});
            }
        }

        int delrow[] = {0, -1, 0, 1};
        int delcol[] = {-1, 0, 1, 0};

        while(!q.empty()){
            int row = q.front().first;
            int col = q.front().second;
            q.pop();

            for(int i = 0; i < 4; i++){
                int nrow = row + delrow[i];
                int ncol = col + delcol[i];

                if(nrow >= 0 && nrow < n && ncol >= 0 && ncol < m &&
                   !visited[nrow][ncol] && grid[nrow][ncol] == 1){
                    visited[nrow][ncol] = 1;
                    grid[nrow][ncol] = 0;
                    q.push({nrow, ncol});
                }
            }
        }

        int cnt = 0;
        for(int i = 0; i < n; i++){
            for(int j = 0; j < m; j++){
                if(grid[i][j] == 1){
                    cnt++;
                }
            }
        }

        return cnt;
    }
};

int main() {
    Solution sol;

    vector<vector<int>> grid = {
        {0, 0, 0, 0},
        {1, 0, 1, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 0}
    };

    int result = sol.numEnclaves(grid);
    cout << "Number of enclaves: " << result << endl;

    return 0;
}
