#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

// class Solution {
// private:
//     void display(vector<vector<int>> mat){
//         cout<<"Display"<<endl;
//         int n = mat.size();
//         int m = mat[0].size();

//          for(int i=0;i<n;i++){
//             for(int j=0;j<m;j++){
//                 cout<<mat[i][j]<<" ";
//             }
//             cout<<endl;
//         }
//         cout<<endl;
//     }
// public:
//     vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
//         int n = mat.size();
//         int m = mat[0].size();
        
//         vector<vector<int>> vis(n, vector<int>(m,0));
//         vector<vector<int>> dist(n, vector<int>(m,0));
//         queue<pair<pair<int,int>,int>> q;
//         // ((x,y),distance)
        
//         for(int i=0;i<n;i++){
//             for(int j=0;j<m;j++){
//                 if(mat[i][j] == 0){
//                     q.push({{i,j},0});
//                     vis[i][j] = 1;
//                 }
//                 else{
//                     vis[i][j] = 0;
//                 }
//             }
//         }
        
//         int delrow[] = {-1,0,1,0};
//         int delcol[] = {0,1,-1,0};

//         while(!q.empty()){
//             int row = q.front().first.first;
//             int col = q.front().first.second;
//             int steps = q.front().second;
            
//             q.pop();
//             dist[row][col] = steps;
//             cout<<"row = "<<row<<" col = "<<col<<" steps = "<<steps<<endl;

//             display(dist);
            
//             for(int i=0;i<4;i++){
//                 int nrow = row + delrow[i];
//                 int ncol = col + delcol[i];
                
//                 if(nrow>=0 && nrow<n && ncol>=0 && ncol<m && vis[nrow][ncol] == 0){
//                     q.push({{nrow,ncol},steps+1});
//                     cout<<"nrow = "<<nrow<<" ncol = "<<ncol<<" steps = "<<steps+1<<endl;
//                     vis[nrow][ncol] = 1;
//                 }
//             }
//         }
        
//         return dist;
//     }
// };

class Solution {
public:
    vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
        int rows = mat.size();
        int cols = mat[0].size();
        vector<pair<int, int>> directions = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
        queue<pair<int, int>> q;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (mat[i][j] == 0) {
                    q.push({i, j});
                } else {
                    mat[i][j] = INT_MAX;
                }
            }
        }

        while (!q.empty()) {
            pair<int, int> cell = q.front();
            q.pop();
            int row = cell.first;
            int col = cell.second;

            for (pair<int, int> direction : directions) {
                int newRow = row + direction.first;
                int newCol = col + direction.second;

                if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols && mat[newRow][newCol] > mat[row][col] + 1) {
                    mat[newRow][newCol] = mat[row][col] + 1;
                    q.push({newRow, newCol});
                }
            }
        }

        return mat;        
    }
};

int main() {
    Solution sol;
    vector<vector<int>> mat = {
        {0, 0, 0},
        {0, 1, 0},
        {1, 1, 1}
    };

    vector<vector<int>> result = sol.updateMatrix(mat);

    cout << "Updated Matrix:" << endl;
    for (auto row : result) {
        for (auto val : row) {
            cout << val << " ";
        }
        cout << endl;
    }

    return 0;
}
