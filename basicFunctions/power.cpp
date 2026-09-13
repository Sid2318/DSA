#include <bits/stdc++.h>
using namespace std;

// Normal Power: a^n
// ⏱ Complexity
// Time: O(log n)
// Space: O(1)

long long power(long long a, long long n) {
    long long ans = 1;

    while (n > 0) {
        if (n & 1)          // if n is odd
            ans *= a;

        a *= a;             // square the base
        n >>= 1;            // n = n / 2
    }
    return ans;
}

// Power with Mod: (a^n) % mod
long long modPower(long long a, long long n, long long mod) {
    long long ans = 1;

    while (n > 0) {
        if (n & 1)
            ans = (ans * a) % mod;

        a = (a * a) % mod;
        n >>= 1;
    }
    return ans;
}

int main() {
    long long a = 2, n1 = 10;
    long long n2 = 100, mod = 1000000007;

    cout << "Power (without MOD): " << power(a, n1) << endl;
    cout << "Power (with MOD): " << modPower(a, n2, mod) << endl;

    return 0;
}
