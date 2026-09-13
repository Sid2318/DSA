#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    // 1️⃣ Pure Recursion
    int recur(int idx, vector<int>& nums) {
        int n = nums.size();

        // base case: already at last index
        if (idx >= n - 1) return 0;

        int minJumps = INT_MAX;
        for (int j = 1; j <= nums[idx]; j++) {
            int next = idx + j;
            if (next < n) {
                int result = recur(next, nums);
                if (result != INT_MAX) {
                    minJumps = min(minJumps, 1 + result);
                }
            }
        }

        return minJumps;
    }

    // 2️⃣ Memoization (Top-Down DP)
    int memo(int idx, vector<int>& nums, vector<int>& dp) {
        int n = nums.size();

        if (idx >= n - 1) return 0;
        if (dp[idx] != -1) return dp[idx];

        int minJumps = INT_MAX;
        for (int j = 1; j <= nums[idx]; j++) {
            int next = idx + j;
            if (next < n) {
                int result = memo(next, nums, dp);
                if (result != INT_MAX) {
                    minJumps = min(minJumps, 1 + result);
                }
            }
        }

        return dp[idx] = minJumps;
    }

    // 3️⃣ Tabulation (Bottom-Up DP)
    int tab(vector<int>& nums) {
        int n = nums.size();
        vector<int> dp(n, INT_MAX);

        dp[n-1] = 0; // no jumps needed at the last index

        for (int i = n - 2; i >= 0; i--) {
            for (int j = 1; j <= nums[i] && i + j < n; j++) {
                if (dp[i + j] != INT_MAX) {
                    dp[i] = min(dp[i], 1 + dp[i + j]);
                }
            }
        }

        return dp[0];
    }

    // 4️⃣ Optimized Greedy
    int greedy(vector<int>& nums) {
        int jumps = 0, curEnd = 0, farthest = 0;

        for (int i = 0; i < nums.size() - 1; i++) {
            farthest = max(farthest, i + nums[i]);
            if (i == curEnd) {
                jumps++;
                curEnd = farthest;
            }
        }

        return jumps;
    }

public:
    int jump(vector<int>& nums) {
        int n = nums.size();

        // 1️⃣ Recursion
        // return recur(0, nums);

        // 2️⃣ Memoization
        // vector<int> dp(n, -1);
        // return memo(0, nums, dp);

        // 3️⃣ Tabulation
        // return tab(nums);

        // 4️⃣ Optimized Greedy
        return greedy(nums);
    }
};

int main() {
    // Hardcoded test case
    vector<int> nums = {2, 3, 1, 1, 4};  // Expected output: 2

    Solution sol;
    int ans = sol.jump(nums);

    cout << "Minimum jumps to reach the end: " << ans << endl;

    return 0;
}
