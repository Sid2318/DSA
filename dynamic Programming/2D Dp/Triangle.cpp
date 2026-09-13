#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    int recur(vector<vector<int>>& triangle ,int n, int i ,int j){
        if(i>=n){
            return 0;
        }

        int plusOne = recur(triangle,n,i+1,j+1);
        int sameOne = recur(triangle,n,i+1,j);

        return min(plusOne,sameOne) + triangle[i][j];
    }

    int memo(vector<vector<int>>& triangle ,int n, int i ,int j,vector<vector<int>>& dp){
        if(i>=n){
            return 0;
        }
        if(dp[i][j] != -1){
            return dp[i][j];
        }

        int plusOne = memo(triangle,n,i+1,j+1,dp);
        int sameOne = memo(triangle,n,i+1,j,dp);

        return dp[i][j] = min(plusOne,sameOne) + triangle[i][j];
    }

    int tab(vector<vector<int>>& triangle ,int n){
        vector<vector<int>> dp(n, vector<int>(n,0));    
        
        for(int i=0;i<n;i++){
            dp[n-1][i] = triangle[n-1][i];
        }

        for(int i = n-2;i>=0;i--){
            for(int j=i;j>=0;j--){
                int plusOne = dp[i+1][j];
                int sameOne = dp[i+1][j+1];
                dp[i][j] = min(plusOne,sameOne) + triangle[i][j];
            }
        }

        return dp[0][0];
    }

    int opt(vector<vector<int>>& triangle ,int n){
        vector<int> front(n,0), curr(n,0);
        
        for(int i=0;i<n;i++){
            front[i] = triangle[n-1][i];
        }

        for(int i = n-2;i>=0;i--){
            for(int j=i;j>=0;j--){
                int plusOne = front[j];
                int sameOne = front[j+1];
                curr[j] = min(plusOne,sameOne) + triangle[i][j];
            }
            front = curr;
        }

        return front[0];
    }

public:
    int minimumTotal(vector<vector<int>>& triangle) {
        int n = triangle.size();

        // recursion
        // return recur(triangle,n,0,0);

        // memo
        // vector<vector<int>> dp(n, vector<int>(triangle.back().size(),-1));
        // return memo(triangle,n,0,0,dp);

        // tab
        // return tab(triangle,n);

        // space optimized
        return opt(triangle,n);
    }
};

int main() {
    Solution sol;

    // ✅ Ready-made test case
    vector<vector<int>> triangle = {
        {2},
        {3,4},
        {6,5,7},
        {4,1,8,3}
    };

    cout << "Minimum Path Sum = " << sol.minimumTotal(triangle) << endl;
    return 0;
}
