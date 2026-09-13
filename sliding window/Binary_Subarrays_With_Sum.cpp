#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    int numSubarraysWithSumwho(vector<int>& nums, int goal) {
        int l = 0, r = 0;
        int noOfSum = 0;
        int sum = 0;
        if (goal < 0) return 0;

        while (r < nums.size()) {
            sum += nums[r];
            while (sum > goal) {
                sum -= nums[l];
                l++;
            }
            noOfSum += (r - l + 1);
            r++;
        }
        return noOfSum;
    }

    int numSubarraysWithSum(vector<int>& nums, int goal) {
        return numSubarraysWithSumwho(nums, goal) - numSubarraysWithSumwho(nums, goal - 1);
    }
};

int main() {
    Solution sol;

    // 🔹 Sample Input
    vector<int> nums = {1, 0, 1, 0, 1};
    int goal = 2;

    // 🔹 Function Call
    int result = sol.numSubarraysWithSum(nums, goal);

    // 🔹 Output
    cout << "Number of subarrays with sum " << goal << ": " << result << endl;

    return 0;
}
