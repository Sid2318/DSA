// Bottom up approch to partition problems

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

class Solution {
public:
    vector<vector<ll>> dp;

    // 1️⃣ Pure Recursion (Exponential)
    ll recur(int i, int j, vector<int>& nums) {
        if (i > j) return 0;

        ll maxi = 0;

        for (int k = i; k <= j; k++) {
            ll coins = nums[i-1] * nums[k] * nums[j+1]
                     + recur(i, k-1, nums)
                     + recur(k+1, j, nums);

            maxi = max(maxi, coins);
        }

        return maxi;
    }

    // 2️⃣ Memoization (Top-Down DP)
    ll memo(int i, int j, vector<int>& nums) {
        if (i > j) return 0;
        if (dp[i][j] != -1) return dp[i][j];

        ll maxi = 0;

        for (int k = i; k <= j; k++) {
            ll coins = nums[i-1] * nums[k] * nums[j+1]
                     + memo(i, k-1, nums)
                     + memo(k+1, j, nums);

            maxi = max(maxi, coins);
        }

        return dp[i][j] = maxi;
    }

    // 3️⃣ Tabulation (Bottom-Up DP)
    ll tabulation(vector<int>& nums) {
        int n = nums.size();
        vector<vector<ll>> dp(n, vector<ll>(n, 0));

        // length of interval
        for (int len = 1; len <= n-2; len++) {
            for (int i = 1; i + len - 1 <= n-2; i++) {
                int j = i + len - 1;

                ll maxi = 0;

                for (int k = i; k <= j; k++) {
                    ll coins = nums[i-1] * nums[k] * nums[j+1]
                             + dp[i][k-1]
                             + dp[k+1][j];

                    maxi = max(maxi, coins);
                }

                dp[i][j] = maxi;
            }
        }

        return dp[1][n-2];
    }

    ll maxCoins(vector<int>& nums) {
        int n = nums.size();

        // Add dummy boundaries
        nums.insert(nums.begin(), 1);
        nums.push_back(1);

        // Choose approach

        // 🔹 Recursion
        // return recur(1, n, nums);

        // 🔹 Memoization
        dp.assign(n+2, vector<ll>(n+2, -1));
        // return memo(1, n, nums);

        // 🔹 Tabulation
        return tabulation(nums);
    }
};

int main() {
    Solution sol;

    vector<int> nums = {3, 1, 5, 8};

    cout << "Maximum Coins: " << sol.maxCoins(nums) << endl;

    return 0;
}


/*
=====================  APPROACH EXPLANATION  =====================

Problem: Burst Balloons (Max Coins)

Key Idea:
Instead of thinking "which balloon to burst first",
we think "which balloon to burst LAST" in a range.

Why?
Because if balloon k is burst LAST in range [i, j],
then all balloons inside that range are already gone.
So the only remaining neighbors of k are:
    left  -> i-1
    right -> j+1

Thus, coins gained =
    nums[i-1] * nums[k] * nums[j+1]

State Definition:
    dp[i][j] = maximum coins from bursting balloons in range [i, j]

Transition:
    dp[i][j] =
        max over k from i to j:
            nums[i-1] * nums[k] * nums[j+1]
          + dp[i][k-1]
          + dp[k+1][j]

Why add 1 at boundaries?
We insert 1 at beginning and end because:
- If there is no balloon on one side, treat it as 1
- This removes edge cases
- Makes formula uniform

Time Complexity:
    Number of states = O(n^2)
    For each state we try n partitions
    Total = O(n^3)

Space Complexity:
    O(n^2)

How to Identify This Pattern?
This is Partition DP:
- We choose a point k
- Left and right become independent
- Combine both results with some cost

Similar Problems:
- Matrix Chain Multiplication
- Cutting Sticks
- Minimum Cost Tree From Leaf Values

Mental Model:
Whenever you see:
    "Choose one element and combine left and right parts"
Think Partition DP.

===================================================================
*/
