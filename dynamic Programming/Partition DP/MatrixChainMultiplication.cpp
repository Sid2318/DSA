#include <bits/stdc++.h>
using namespace std;

class Solution {
  private:
    int recur(int i, int j,vector<int> &arr ){
        if(i==j){
            return 0;
        }
        
        int mini = 1e9;
        for(int k =i;k<j;k++){
            int step = (arr[i-1]* arr[k]* arr[j]) + recur(i,k,arr) + recur(k+1,j,arr);
            if(step < mini){
                mini = step;
            }
        }
        
        return mini;
    }
    
    int memo(int i, int j,vector<int> &arr,vector<vector<int>>& dp ){
        if(i==j){
            return 0;
        }
        
        if(dp[i][j] != -1){
            return dp[i][j];
        }
        
        int mini = 1e9;
        for(int k =i;k<j;k++){
            int step = (arr[i-1]* arr[k]* arr[j]) + memo(i,k,arr,dp) + memo(k+1,j,arr,dp);
            if(step < mini){
                mini = step;
            }
        }
        
        return dp[i][j] = mini;
    }
    
    int tab(int n,vector<int> &arr){
        vector<vector<int>> dp(n, vector<int>(n,0));
        for(int i=n-1;i>=1;i--){
            for(int j=i+1;j<n;j++){
                int mini = 1e9;
                for(int k =i;k<j;k++){
                    int step = (arr[i-1]* arr[k]* arr[j]) + dp[i][k] + dp[k+1][j];
                    if(step < mini){
                        mini = step;
                    }
                }
                
                dp[i][j] = mini;
            }
        }
        
        return dp[1][n-1];
    }
    
  public:
    int matrixMultiplication(vector<int> &arr) {
        int n = arr.size();
        return tab(n,arr);
    }
};

int main() {
    // Readymade input
    // Example: arr = {40, 20, 30, 10, 30}
    // Means matrices are: 40x20, 20x30, 30x10, 10x30
    vector<int> arr = {40, 20, 30, 10, 30};

    Solution obj;
    cout << obj.matrixMultiplication(arr) << endl;

    return 0;
}
