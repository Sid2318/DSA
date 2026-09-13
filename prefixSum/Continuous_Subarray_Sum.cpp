#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool checkSubarraySum(vector<int>& nums, int k) {
        unordered_map<int,int> mpp;
        int prefixSum = 0;
        mpp[0] = 0;

        for(int i=0;i<nums.size();i++){
            prefixSum  = (prefixSum + nums[i])%k;
            if(mpp.find(prefixSum) != mpp.end()){
                if(i+1 - mpp[prefixSum] >= 2){
                    return true;
                }
            }
            else{
                mpp[prefixSum] = i+1;
            }
        }
        return false;
    }
};

int main() {
    Solution obj;

    // Example 1
    vector<int> nums1 = {23, 2, 4, 6, 7};
    int k1 = 6;
    cout << "Example 1: " << (obj.checkSubarraySum(nums1, k1) ? "True" : "False") << endl;

    // Example 2
    vector<int> nums2 = {23, 2, 6, 4, 7};
    int k2 = 13;
    cout << "Example 2: " << (obj.checkSubarraySum(nums2, k2) ? "True" : "False") << endl;

    // Example 3
    vector<int> nums3 = {5, 0, 0, 0};
    int k3 = 3;
    cout << "Example 3: " << (obj.checkSubarraySum(nums3, k3) ? "True" : "False") << endl;

    return 0;
}
