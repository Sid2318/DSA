#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    int recur(int i, int buy, int k, int n, vector<int>& prices) {
        if (k == 0 || i == n) {
            return 0;
        }

        int profit = 0;
        if (buy) {
            profit = max(-prices[i] + recur(i + 1, 0, k, n, prices), // buy
                         +0 + recur(i + 1, 1, k, n, prices)          // not buy
            );
        } else {
            profit = max(prices[i] + recur(i + 1, 1, k - 1, n, prices), // sell
                         +0 + recur(i + 1, 0, k, n, prices) // not sell
            );
        }
        return profit;
    }

    int memo(int i, int buy, int k, int n, vector<int>& prices,
             vector<vector<vector<int>>>& dp) {
        if (k == 0 || i == n) {
            return 0;
        }

        if (dp[i][buy][k] != -1) {
            return dp[i][buy][k];
        }

        int profit = 0;
        if (buy) {
            profit = max(-prices[i] + memo(i + 1, 0, k, n, prices, dp), // buy
                         +0 + memo(i + 1, 1, k, n, prices, dp) // not buy
            );
        } else {
            profit =
                max(prices[i] + memo(i + 1, 1, k - 1, n, prices, dp), // sell
                    +0 + memo(i + 1, 0, k, n, prices, dp) // not sell
                );
        }
        return dp[i][buy][k] = profit;
    }

    int tab(int k, int n, vector<int>& prices) {
        vector<vector<vector<int>>> dp(
            n + 1, vector<vector<int>>(2, vector<int>(k + 1, 0)));

        for (int i = n - 1; i >= 0; i--) {
            for (int j = 0; j <= 1; j++) {
                for (int c = 1; c <= k; c++) {
                    if (j) {
                        dp[i][j][c] = max(-prices[i] + dp[i + 1][0][c], // buy
                                          +0 + dp[i + 1][1][c] // not buy
                        );
                    } else {
                        dp[i][j][c] =
                            max(prices[i] + dp[i + 1][1][c - 1], // sell
                                +0 + dp[i + 1][0][c]             // not sell
                            );
                    }
                }
            }
        }

        return dp[0][1][k];
    }

    int opt(int k, int n, vector<int>& prices) {
        vector<vector<int>> after(2, vector<int>(k + 1, 0));
        vector<vector<int>> curr(2, vector<int>(k + 1, 0));

        for (int i = n - 1; i >= 0; i--) {
            for (int j = 0; j <= 1; j++) {
                for (int c = 1; c <= k; c++) {
                    if (j) {
                        curr[j][c] = max(-prices[i] + after[0][c], // buy
                                         +0 + after[1][c]          // not buy
                        );
                    } else {
                        curr[j][c] = max(prices[i] + after[1][c - 1], // sell
                                         +0 + after[0][c] // not sell
                        );
                    }
                }
            }
            after = curr;
        }

        return after[1][k];
    }

    int recur2(int i, int k, int n, vector<int>& prices, int trans) {
        if (i == n || trans == k + 1) {
            return 0;
        }

        int profit = 0;
        if (trans % 2 == 0) {
            profit =
                max(-prices[i] + recur2(i + 1, k, n, prices, trans + 1), // buy
                    +0 + recur2(i + 1, k, n, prices, trans) // not buy
                );
        } else {
            profit =
                max(prices[i] + recur2(i + 1, k, n, prices, trans + 1), // sell
                    +0 + recur2(i + 1, k, n, prices, trans) // not sell
                );
        }
        return profit;
    }

    int memo2(int i, int k, int n, vector<int>& prices, int trans,
              vector<vector<int>> dp) {
        if (i == n || trans == k + 1) {
            return 0;
        }

        if (dp[i][trans] != -1) {
            return dp[i][trans];
        }

        int profit = 0;
        if (trans % 2 == 0) {
            profit = max(
                -prices[i] + memo2(i + 1, k, n, prices, trans + 1, dp), // buy
                +0 + memo2(i + 1, k, n, prices, trans, dp) // not buy
            );
        } else {
            profit = max(
                prices[i] + memo2(i + 1, k, n, prices, trans + 1, dp), // sell
                +0 + memo2(i + 1, k, n, prices, trans, dp) // not sell
            );
        }
        return dp[i][trans] = profit;
    }

    int tab2(int k, int n, vector<int>& prices) {
        vector<vector<int>> dp(n + 1, vector<int>(k*2 + 1, 0));

        for (int i = n - 1; i >= 0; i++) {
            for (int trans = 2*k - 1; trans >= 0; trans--) {
                if (trans % 2 == 0) {
                    dp[i][trans] = max(
                        -prices[i] +
                            dp[i + 1][trans + 1], // buy
                        +0 + dp[i + 1][trans] // not buy
                    );
                } else {
                    dp[i][trans]= max(
                        prices[i] +
                            dp[i + 1][trans + 1], // sell
                        +0 + dp[i + 1][trans] // not sell
                    );
                }
            }
        }

        return dp[0][0];
    }

public:
    int maxProfit(int k, vector<int>& prices) {
        int n = prices.size();

        // -----------------------Approch 1 --------------------
        // recur
        // return recur(0, 1, k, n, prices);

        // memo
        //  vector<vector<vector<int>>> dp(n, vector<vector<int>>(2,
        //  vector<int>(k+1, -1))); return memo(0, 1, k, n, prices, dp);

        // tab
        // return tab(k, n, prices);

        // opt
         return opt(k, n, prices);

        // -----------------------Approch 2 --------------------
        // by using transaction approch
        //  b s b s
        //  e o e o
        //  0 1 2 3

        // recur
        // return recur2(0, k * 2, n, prices, 0);

        // memmo
        //  vector<vector<int>> dp(n, vector<int>(k*2 + 1, -1));
        //  return memo2(0,k*2,n,prices,0,dp);

        // tab
        // return tab2(k, n, prices);
    }
};

int main() {
    Solution s;

    // ✅ Example input
    vector<int> prices = {3, 2, 6, 5, 0, 3};
    int k = 2;

    cout << "Maximum Profit: " << s.maxProfit(k, prices) << endl;
    return 0;
}