#include <bits/stdc++.h>
using namespace std;

// Function to apply range updates efficiently using Difference Array
vector<int> applyRangeUpdates(int n, vector<array<int,3>> &queries) {
    // Step 1: create diff array of size n+1
    vector<int> diff(n + 1, 0);

    // Step 2: Apply updates in O(1)
    for (auto &q : queries) {
        int L = q[0];
        int R = q[1];
        int val = q[2];

        diff[L] += val;
        if (R + 1 <= n - 1)
            diff[R + 1] -= val;
    }

    // Step 3: Build final array using prefix sum
    vector<int> arr(n, 0);
    int current = 0;

    for (int i = 0; i < n; i++) {
        current += diff[i];
        arr[i] = current;
    }
    return arr;
}

int main() {
    int n = 10;

    // Each query = {L, R, val}
    vector<array<int,3>> queries = {
        {2, 6, 5},   // +5 on range 2..6
        {1, 3, 10},  // +10 on range 1..3
        {5, 9, -3}   // -3 on range 5..9
    };

    vector<int> result = applyRangeUpdates(n, queries);

    // Print final array
    for (int x : result) cout << x << " ";
    cout << endl;

    return 0;
}
