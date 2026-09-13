#include <iostream>
#include <vector>
#include <climits>
using namespace std;

class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {
        int minlen = INT_MAX;
        int l = 0;
        int r = 0;
        while (r < nums.size()) {
            target -= nums[r];
            if (target <= 0) {
                minlen = min(minlen, (r - l + 1));
            }
            while (target < 0) {
                target += nums[l];
                l++;
                if (target <= 0) {
                    minlen = min(minlen, (r - l + 1));
                }
            }
            r++;
        }
        if (minlen == INT_MAX) {
            return 0;
        }
        return minlen;
    }
};

int main() {
    // Sample input
    vector<int> nums = {2, 3, 1, 2, 4, 3};
    int target = 7;

    Solution sol;
    int result = sol.minSubArrayLen(target, nums);

    cout << "Minimum length of subarray with sum >= " << target << " is: " << result << endl;

    return 0;
}
