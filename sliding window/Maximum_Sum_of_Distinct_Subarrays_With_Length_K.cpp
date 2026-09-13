#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

class Solution {
public:
    long long maximumSubarraySum(vector<int>& nums, int k) {
        int l = 0, r = 0;
        long long sum = 0, maxsum = 0;
        unordered_map<int, int> mpp;

        while (r < nums.size()) {
            mpp[nums[r]]++;
            sum += nums[r];

            while (mpp[nums[r]] > 1) {
                mpp[nums[l]]--;
                sum -= nums[l];
                l++;
            }

            if (r - l + 1 == k) {
                maxsum = max(maxsum, sum);
                mpp[nums[l]]--;
                sum -= nums[l];
                l++;
            }

            r++;
        }

        return maxsum;
    }
};

int main() {
    // Sample input
    vector<int> nums = {1, 2, 1, 3, 4, 5};
    int k = 3;

    Solution sol;
    long long result = sol.maximumSubarraySum(nums, k);
    cout << "Maximum sum of subarray of size " << k << " with distinct elements is: " << result << endl;

    return 0;
}
