#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    bool recur(int i, int target, vector<int>& nums) {
        if (target == 0) {
            return true;
        }
        if (i == 0) {
            return (nums[0] == target);
        }

        bool notTake = recur(i - 1, target, nums);
        bool take = false;
        if (nums[i] <= target) {
            take = recur(i - 1, target - nums[i], nums);
        }

        return take | notTake;
    }

    bool memo(int i, int target, vector<int>& nums, vector<vector<int>>& dp) {
        if (target == 0) {
            return true;
        }
        if (i == 0) {
            return (nums[0] == target);
        }

        if (dp[i][target] != -1) {
            return dp[i][target];
        }

        bool notTake = memo(i - 1, target, nums, dp);
        bool take = false;
        if (nums[i] <= target) {
            take = memo(i - 1, target - nums[i], nums, dp);
        }

        return dp[i][target] = take | notTake;
    }

    bool tab(int n, int target, vector<int>& nums) {
        vector<vector<bool>> dp(n, vector<bool>(target + 1, 0));

        for (int i = 0; i < n; i++) {
            dp[i][0] = true;
        }

        if (nums[0] <= target) {
            dp[0][nums[0]] = true;
        }
        for (int i = 1; i < n; i++) {
            for (int k = 1; k <= target; k++) {
                bool notTake = dp[i - 1][k];
                bool take = false;
                if (nums[i] <= k) {
                    take = dp[i - 1][k - nums[i]];
                }

                dp[i][k] = take | notTake;
            }
        }

        return dp[n - 1][target];
    }

    bool opt(int n, int target, vector<int>& nums) {
        vector<bool> prev(target+1,0);
        vector<bool> curr(target+1,0);

        prev[0] = curr[0] = true;
        if (nums[0] <= target) prev[nums[0]] = true;

        for (int i = 1; i < n; i++) {
            for (int k = 1; k <= target; k++) {
                bool notTake = prev[k];
                bool take = false;
                if (nums[i] <= k) {
                    take = prev[k - nums[i]];
                }

                curr[k] = take | notTake;
            }
            prev = curr;
        }

        return prev[target];
    }

public:
    bool canPartition(vector<int>& nums) {
        int n = nums.size();
        int totalSum = 0;

        for (int i = 0; i < n; i++) {
            totalSum += nums[i];
        }

        if (totalSum % 2 != 0) {
            return false;
        }

        // recur
        // return recur(n - 1, totalSum / 2, nums);

        // memo
        // vector<vector<int>> dp(n, vector<int>(totalSum/2 + 1,-1));
        // return memo(n - 1, totalSum / 2, nums,dp);

        // tab
        // return tab(n, totalSum / 2, nums);

        // opt
        return opt(n, totalSum / 2, nums);
    }
};

int main() {
    Solution sol;

    // Sample input
    vector<int> nums = {1, 5, 11, 5}; 

    if (sol.canPartition(nums)) {
        cout << "Yes, can partition into two equal subsets." << endl;
    } else {
        cout << "No, cannot partition into two equal subsets." << endl;
    }

    return 0;
}
