#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    int recur(int i, int j, vector<int>& cuts) {
        if (i > j) {
            return 0;
        }

        int mini = 1e9;
        for (int idx = i; idx <= j; idx++) {
            int cost = cuts[j + 1] - cuts[i - 1] + recur(i, idx - 1, cuts) +
                       recur(idx + 1, j, cuts);
            mini = min(mini, cost);
        }

        return mini;
    }

    int memo(int i, int j, vector<int>& cuts, vector<vector<int>>& dp) {
        if (i > j) {
            return 0;
        }
        if (dp[i][j] != -1) {
            return dp[i][j];
        }

        int mini = 1e9;
        for (int idx = i; idx <= j; idx++) {
            int cost = cuts[j + 1] - cuts[i - 1] + memo(i, idx - 1, cuts, dp) +
                       memo(idx + 1, j, cuts, dp);
            mini = min(mini, cost);
        }

        return dp[i][j] = mini;
    }

    int tab(int c, int n, vector<int>& cuts) {
        vector<vector<int>> dp(c + 2, vector<int>(c + 2, 0));

        for (int i = c; i >= 1; i--) {
            for (int j = 1; j <= c; j++) {
                if(i>j) continue;
                int mini = 1e9;
                for (int idx = i; idx <= j; idx++) {
                    int cost = cuts[j + 1] - cuts[i - 1] +
                               dp[i][idx - 1] +
                               dp[idx + 1][j];
                    mini = min(mini, cost);
                }

                dp[i][j] = mini;
            }
        }

        return dp[1][c];
    }

public:
    int minCost(int n, vector<int>& cuts) {
        cuts.insert(cuts.begin(), 0);
        cuts.push_back(n);
        sort(cuts.begin(), cuts.end());
        int c = cuts.size() - 2;

        // recur
        //  return recur(1,cuts.size()-2,cuts);

        // memo
        // vector<vector<int>> dp(c+1, vector<int>(c+1,-1));
        // return memo(1,c,cuts,dp);

        // tab
        return tab(c, n, cuts);
    }
};

int main() {
    int n = 9;
    vector<int> cuts = {5, 6, 1, 4};

    Solution obj;
    cout << obj.minCost(n, cuts) << endl;

    return 0;
}
