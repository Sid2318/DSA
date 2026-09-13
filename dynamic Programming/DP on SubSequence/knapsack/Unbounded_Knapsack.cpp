#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    // 🔹 1. Recursion
    int recur(vector<int>& wt, vector<int>& val, int i, int W) {
        if (i == 0) {
            // You can take multiple of the 0th item
            return (W / wt[0]) * val[0];
        }

        int notTake = recur(wt, val, i - 1, W);
        int take = INT_MIN;
        if (W >= wt[i]) {
            take = val[i] + recur(wt, val, i, W - wt[i]); // stay on same i
        }

        return max(take, notTake);
    }

    // 🔹 2. Memoization
    int memo(vector<int>& wt, vector<int>& val, int i, int W, vector<vector<int>>& dp) {
        if (i == 0) {
            return (W / wt[0]) * val[0];
        }
        if (dp[i][W] != -1) return dp[i][W];

        int notTake = memo(wt, val, i - 1, W, dp);
        int take = INT_MIN;
        if (W >= wt[i]) {
            take = val[i] + memo(wt, val, i, W - wt[i], dp); // same i
        }

        return dp[i][W] = max(take, notTake);
    }

    // 🔹 3. Tabulation
    int tab(vector<int>& wt, vector<int>& val, int n, int W) {
        vector<vector<int>> dp(n, vector<int>(W + 1, 0));

        // Base case
        for (int w = wt[0]; w <= W; w++) {
            dp[0][w] = (w / wt[0]) * val[0];
        }

        for (int i = 1; i < n; i++) {
            for (int w = 0; w <= W; w++) {
                int notTake = dp[i - 1][w];
                int take = INT_MIN;
                if (w >= wt[i]) {
                    take = val[i] + dp[i][w - wt[i]]; // same row (unbounded)
                }
                dp[i][w] = max(take, notTake);
            }
        }
        return dp[n - 1][W];
    }

    // 🔹 4. Space Optimization (2-row)
    int opt(vector<int>& wt, vector<int>& val, int n, int W) {
        vector<int> prev(W + 1, 0), curr(W + 1, 0);

        for (int w = wt[0]; w <= W; w++) {
            prev[w] = (w / wt[0]) * val[0];
        }

        for (int i = 1; i < n; i++) {
            for (int w = 0; w <= W; w++) {
                int notTake = prev[w];
                int take = INT_MIN;
                if (w >= wt[i]) {
                    take = val[i] + curr[w - wt[i]]; // current row used
                }
                curr[w] = max(take, notTake);
            }
            prev = curr;
        }
        return prev[W];
    }

    // 🔹 5. Most Optimized (1-row)
    int Mopt(vector<int>& wt, vector<int>& val, int n, int W) {
        vector<int> dp(W + 1, 0);

        for (int i = 0; i < n; i++) {
            for (int w = wt[i]; w <= W; w++) {  // forward iteration
                dp[w] = max(dp[w], val[i] + dp[w - wt[i]]);
            }
        }

        return dp[W];
    }

public:
    int unboundedKnapsack(int W, vector<int>& val, vector<int>& wt) {
        int n = val.size();

        // Uncomment to test any version

        // return recur(wt, val, n - 1, W);

        // vector<vector<int>> dp(n, vector<int>(W + 1, -1));
        // return memo(wt, val, n - 1, W, dp);

        // return tab(wt, val, n, W);

        // return opt(wt, val, n, W);

        return Mopt(wt, val, n, W); // Most optimized
    }
};

int main() {
    // 🔹 Ready-made example input
    int W = 8;
    vector<int> wt = {2, 4, 6};
    vector<int> val = {5, 11, 13};

    Solution obj;
    int ans = obj.unboundedKnapsack(W, val, wt);

    cout << "Weights: ";
    for (int w : wt) cout << w << " ";
    cout << "\nValues:  ";
    for (int v : val) cout << v << " ";
    cout << "\nMax Capacity = " << W << endl;

    cout << "\n✅ Maximum value in Unbounded Knapsack = " << ans << endl;

    return 0;
}
