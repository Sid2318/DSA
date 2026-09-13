#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    int recur(int i, vector<int>& v, int T) {
        if (i == 0) {
            if (T % v[0] == 0)
                return T / v[0];
            return 1e9;
        }

        int notTake = recur(i - 1, v, T);
        int take = 1e9;
        if (T >= v[i])
            take = 1 + recur(i, v, T - v[i]);

        return min(take, notTake);
    }

    int memo(int i, vector<int>& v, int T, vector<vector<int>>& dp) {
        if (i == 0) {
            if (T % v[0] == 0)
                return T / v[0];
            return 1e9;
        }

        if (dp[i][T] != 1e9)
            return dp[i][T];

        int notTake = memo(i - 1, v, T, dp);
        int take = 1e9;
        if (T >= v[i])
            take = 1 + memo(i, v, T - v[i], dp);

        return dp[i][T] = min(take, notTake);
    }

    int tab(int n, vector<int>& v, int T) {
        vector<vector<int>> dp(n, vector<int>(T + 1, 0));

        for (int tar = 0; tar <= T; tar++) {
            if (tar % v[0] == 0)
                dp[0][tar] = tar / v[0];
            else
                dp[0][tar] = 1e9;
        }

        for (int i = 1; i < n; i++) {
            for (int tar = 0; tar <= T; tar++) {
                int notTake = dp[i - 1][tar];
                int take = 1e9;
                if (tar >= v[i])
                    take = 1 + dp[i][tar - v[i]];

                dp[i][tar] = min(take, notTake);
            }
        }

        return dp[n - 1][T];
    }

    int opt(int n, vector<int>& v, int T) {
        vector<int> prev(T + 1, 0), curr(T + 1, 0);

        for (int tar = 0; tar <= T; tar++) {
            if (tar % v[0] == 0)
                prev[tar] = tar / v[0];
            else
                prev[tar] = 1e9;
        }

        for (int i = 1; i < n; i++) {
            for (int tar = 0; tar <= T; tar++) {
                int notTake = prev[tar];
                int take = 1e9;
                if (tar >= v[i])
                    take = 1 + curr[tar - v[i]];

                curr[tar] = min(take, notTake);
            }
            prev = curr;
        }

        return prev[T];
    }

public:
    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();
        int ans = opt(n, coins, amount);
        if (ans >= 1e9)
            return -1;
        return ans;
    }
};

int main() {
    Solution sol;

    // 🔹 Example input:
    vector<int> coins = {1, 2, 5};
    int amount = 11;

    int result = sol.coinChange(coins, amount);

    cout << "Minimum coins needed: " << result << endl;

    return 0;
}
