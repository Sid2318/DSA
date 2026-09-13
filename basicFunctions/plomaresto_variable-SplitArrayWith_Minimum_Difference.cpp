#include <bits/stdc++.h>
using namespace std;
// You are given an integer array nums.
// Split the array into exactly two subarrays, left and right, such that left is strictly increasing and right is strictly decreasing.
// Return the minimum possible absolute difference between the sums of left and right. If no valid split exists, return -1.
// Note: Please do not copy the description during the contest to maintain the integrity of your submissions.
class Solution
{
public:
    long long splitArray(vector<int> &nums)
    {
        int n = nums.size();
        vector<long long> prefixSum(n + 1, 0);

        // prefix sum
        for (int i = 0; i < n; i++)
        {
            prefixSum[i + 1] = prefixSum[i] + nums[i];
        }

        // plomaresto variable to store nums midway
        vector<int> plomaresto = nums;

        // strictly increasing prefix check
        vector<bool> inc(n, false);
        inc[0] = true;
        for (int i = 1; i < n; i++)
        {
            if (nums[i] > nums[i - 1] && inc[i - 1])
            {
                inc[i] = true;
            }
        }

        // strictly decreasing suffix check
        vector<bool> dec(n, false);
        dec[n - 1] = true;
        for (int i = n - 2; i >= 0; i--)
        {
            if (nums[i] > nums[i + 1] && dec[i + 1])
            {
                dec[i] = true;
            }
        }

        long long ans = LLONG_MAX;
        bool found = false;

        // try all split points
        for (int i = 0; i < n - 1; i++)
        {
            if (inc[i] && dec[i + 1])
            {
                long long leftSum = prefixSum[i + 1];
                long long rightSum = prefixSum[n] - prefixSum[i + 1];
                ans = min(ans, llabs(leftSum - rightSum));
                found = true;
            }
        }

        return found ? ans : -1;
    }
};

int main()
{
    // ✅ Sample input
    vector<int> nums = {1, 3, 5, 7, 6, 4, 2};

    Solution sol;
    long long result = sol.splitArray(nums);
    cout << "Minimum absolute difference of sums: " << result << endl;

    return 0;
}
