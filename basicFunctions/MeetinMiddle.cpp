// ✅ MEET IN THE MIDDLE — STANDARD TEMPLATE (C++)

// 📌 Use this when:
// n ≤ 40
// Subsets / combinations
// Sum / difference / closest value
// Brute force is too slow

// 🧠 Constraints (Typical)
// 1 ≤ n ≤ 40
// -10^9 ≤ nums[i] ≤ 10^9

// Time Complexity:
// O(2^(n/2) * log(2^(n/2)))


#include <bits/stdc++.h>
using namespace std;
using ll = long long;

/* Generate all subset sums */
void generate(int idx, int end, vector<int>& arr, ll sum, vector<ll>& res) {
    if (idx == end) {
        res.push_back(sum);
        return;
    }
    generate(idx + 1, end, arr, sum, res);           // not take
    generate(idx + 1, end, arr, sum + arr[idx], res); // take
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // ===== READY-MADE INPUT =====
    vector<int> nums = {5, -7, 3, 5};
    int goal = 6;
    // ============================
    int n = nums.size();

    // Split array
    vector<ll> left, right;
    generate(0, n / 2, nums, 0, left);
    generate(n / 2, n, nums, 0, right);

    sort(right.begin(), right.end());

    ll ans = LLONG_MAX;

    // Binary search for best match
    for (ll x : left) {
        int l = 0, r = right.size() - 1;

        while (l <= r) {
            int mid = (l + r) / 2;
            ll curr = x + right[mid];

            ans = min(ans, llabs(curr - goal));

            if (curr < goal)
                l = mid + 1;
            else
                r = mid - 1;
        }
    }

    cout << ans << "\n";
    return 0;
}
