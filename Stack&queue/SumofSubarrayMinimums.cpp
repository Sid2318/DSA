#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    vector<int> nextSmaller(vector<int>& arr) {
        int n = arr.size();
        vector<int> v(n, n);  // default n = no smaller element to right
        stack<int> st;

        for(int i = 0; i < n; i++) {
            while(!st.empty() && arr[st.top()] > arr[i]) {
                v[st.top()] = i;
                st.pop();
            }
            st.push(i);
        }

        cout<<"Next Smaller Element Indices: ";
        for (int x : v) cout << x << " ";

        return v;
    }

    vector<int> previousSmaller(vector<int>& arr) {
        int n = arr.size();
        vector<int> v(n, -1); // default -1 = no smaller element to left
        stack<int> st;

        for(int i = n-1; i >= 0; i--) {
            while(!st.empty() && arr[st.top()] >= arr[i]) {
                v[st.top()] = i;
                st.pop();
            }
            st.push(i);
        }

        cout<<"Previous Smaller Element Indices: ";
        for (int x : v) cout << x << " ";

        return v;
    }

public:
    int sumSubarrayMins(vector<int>& arr) {
        int MOD = 1e9 + 7;
        int n = arr.size();
        
        vector<int> next = nextSmaller(arr);      // NSE
        vector<int> prev = previousSmaller(arr);  // PSE
        
        long long sum = 0;
        for(int i = 0; i < n; i++) {
            long long left = i - prev[i];
            long long right = next[i] - i;
            sum = (sum + (arr[i] * left * right) % MOD) % MOD;
        }
        return sum;
    }
};

int main() {
    Solution sol;

    // Example input
    vector<int> arr = {3, 1, 2, 4};
    
    int result = sol.sumSubarrayMins(arr);
    cout << "Sum of Subarray Minimums: " << result << endl;

    return 0;
}
