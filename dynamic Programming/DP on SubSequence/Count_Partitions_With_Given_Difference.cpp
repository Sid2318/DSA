#include <bits/stdc++.h>
using namespace std;

class Solution {
    //     s1-s2 = D
    // totalSum -s2-s2 = D
    // 2 s2 = totalsum-D
    // s2 = totalSum-D /2
private:
    int recur1(int i, vector<int>& nums, int target) {
        if (i == 0) {
            int ways = 0;
            if (target == nums[0])
                ways++;
            if (target == -nums[0])
                ways++;
            return ways;
        }

        int add = recur1(i - 1, nums, target - nums[i]);
        int sub = recur1(i - 1, nums, target + nums[i]);

        return add + sub;
    }

    int recur(int i, vector<int>& v, int sum) {
        if (i == 0) { // do this if number is like [ 0, 0 ,1 ] and we want to
                      // find sum =1
            if (sum == 0 && v[0] == 0) {
                return 2;
            }
            if (sum == 0 || sum == v[0]) {
                return 1;
            }
            return 0;
        }

        int notTake = recur(i - 1, v, sum);
        int take = 0;
        if (v[i] <= sum) {
            take = recur(i - 1, v, sum - v[i]);
        }

        return take + notTake;
    }

    int memo(int i, vector<int>& v, int sum, vector<vector<int>>& dp) {
        if (i == 0) { // do this if number is like [ 0, 0 ,1 ] and we want to
                      // find sum =1
            if (sum == 0 && v[0] == 0) {
                return 2;
            }
            if (sum == 0 || sum == v[0]) {
                return 1;
            }
            return 0;
        }

        if (dp[i][sum] != INT_MAX) {
            return dp[i][sum];
        }

        int notTake = memo(i - 1, v, sum, dp);
        int take = 0;
        if (v[i] <= sum) {
            take = memo(i - 1, v, sum - v[i], dp);
        }

        return dp[i][sum] = take + notTake;
    }

    int tab(int n, vector<int>& v, int sum) {
        vector<vector<int>> dp(n, vector<int>(sum + 1, 0));

        // Base cases
        if (v[0] == 0)
            dp[0][0] = 2; // include/exclude 0
        else
            dp[0][0] = 1; // exclude element

        if (v[0] != 0 && v[0] <= sum)
            dp[0][v[0]] = 1;

        for (int i = 1; i < n; i++) {
            for (int s = 1; s <= sum; s++) {
                int notTake = dp[i - 1][s];
                int take = 0;
                if (v[i] <= s)
                    take = dp[i - 1][s - v[i]];
                dp[i][s] = (take + notTake);
            }
        }

        return dp[n - 1][sum];
    }

    int spaceOpt(int n, vector<int>& v, int sum) {
        vector<int> prev(sum + 1, 0), cur(sum + 1, 0);

        // Base case
        if (v[0] == 0)
            prev[0] = 2; // include/exclude 0
        else
            prev[0] = 1; // exclude element

        if (v[0] != 0 && v[0] <= sum)
            prev[v[0]] = 1;

        for (int i = 1; i < n; i++) {
            cur[0] = 1; // sum=0 always 1 way
            for (int s = 1; s <= sum; s++) {
                int notTake = prev[s];
                int take = 0;
                if (v[i] <= s)
                    take = prev[s - v[i]];
                cur[s] = (take + notTake);
            }
            prev = cur;
        }

        return prev[sum];
    }

public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();

        // recur basic dp
        // return recur1(n - 1, nums, target);

        int total = 0;
        for(int i=0;i<n;i++){
            total+=nums[i];
        }

        if (total < target || (total - target) % 2 != 0) return 0;

        int sum = (total-target)/2;

         // recur
        //  return recur(n-1,nums,sum);

        // memo
        // vector<vector<int>> dp(n, vector<int>(sum+1,1e9));
        // return recur(n-1,nums,sum,dp);

        // tab
        // return  tab(n, nums, sum);

        // opt
        return spaceOpt(n, nums, sum);
    }
};

int main() {
    Solution sol;

    // Example Input
    // nums = [1, 1, 2, 3], target = 1
    vector<int> nums = {1, 1, 2, 3};
    int target = 1;

    int result = sol.findTargetSumWays(nums, target);

    cout << "Number of ways to assign + or - to reach target: " << result << endl;

    return 0;
}