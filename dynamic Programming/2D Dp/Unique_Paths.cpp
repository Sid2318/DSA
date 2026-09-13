#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    int recur(int i, int j, int m, int n) {
        if (i == 0 && j == 0)
            return 1;
        if (i < 0 || j < 0)
            return 0;

        int up = recur(i - 1, j, m, n);
        int left = recur(i, j - 1, m, n);

        return left + up;
    }

    int memo(int i, int j, int m, int n, vector<vector<int>>& dp) {
        if (i == 0 && j == 0)
            return 1;
        if (i < 0 || j < 0)
            return 0;

        if (dp[i][j] != -1) {
            return dp[i][j];
        }

        int up = memo(i - 1, j, m, n, dp);
        int left = memo(i, j - 1, m, n, dp);

        return dp[i][j] = left + up;
    }

    int tab(int m, int n) {
        vector<vector<int>> dp(m, vector<int>(n, 0));

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (i == 0 && j == 0) {
                    dp[i][j] = 1;
                } else {
                    int left = 0;
                    int up = 0;
                    if (i > 0) {
                        up = dp[i - 1][j];
                    }
                    if (j > 0) {
                        left = dp[i][j - 1];
                    }

                    dp[i][j] = left + up;
                }
            }
        }

        return dp[m - 1][n - 1];
    }

    int opt(int m, int n) {
        vector<int> prev(n, 0);

        for (int i = 0; i < m; i++) {
            vector<int> temp(n, 0);
            for (int j = 0; j < n; j++) {
                if (i == 0 && j == 0) {
                    temp[j] = 1;
                } else {
                    int left = 0;
                    int up = 0;
                    if (i > 0) {
                        up = prev[j];
                    }
                    if (j > 0) {
                        left = temp[j - 1];
                    }

                    temp[j] = left + up;
                }
            }
            prev = temp;
        }

        return prev[n - 1];
    }

public:
    int uniquePaths(int m, int n) {

        // Recursion
        // TC = O(2^(m+n))
        // SC = O(m+n) (recursive stack)
        // return recur(m-1, n-1, m, n);

        // Memoization
        // vector<vector<int>> dp(m,vector<int>(n,-1));
        // TC = O(m*n)
        // SC = O(m*n) + O(m+n) ≈ O(m*n)
        // return memo(m-1,n-1,m,n,dp);

        // Tabulation
        // TC = O(m*n)
        // SC = O(m*n)
        // return tab(m, n);

        // Space Optimized
        // TC = O(m*n)
        // SC = O(n)
        return opt(m, n);
    }
};

int main() {
    Solution sol;

    int m = 3, n = 7; // Example Input (LeetCode sample)
    // Expected Output = 28

    cout << "Unique Paths: " << sol.uniquePaths(m, n) << endl;

    return 0;

    // For this example:
    // Recursion     -> TC: O(2^(m+n)), SC: O(m+n)
    // Memoization   -> TC: O(m*n),     SC: O(m*n)
    // Tabulation    -> TC: O(m*n),     SC: O(m*n)
    // Optimized DP  -> TC: O(m*n),     SC: O(n)
}
