#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MOD = 1e9 + 7;
const int N = 1e6 + 5; // adjust based on constraints

ll fact[N], invFact[N];


// ======================================================
// 🚀 FAST EXPONENTIATION (BINARY EXP)
// 👉 Computes (a^b) % MOD
// 👉 Use when:
//    - large powers
//    - modular inverse (Fermat)
// ======================================================
ll modExp(ll a, ll b) {
    ll res = 1;
    a %= MOD;

    while (b > 0) {
        if (b % 2 == 1)
            res = (res * a) % MOD;

        a = (a * a) % MOD;
        b /= 2;
    }
    return res;
}


// ======================================================
// 🔥 MODULAR INVERSE (FERMAT'S LITTLE THEOREM)
// 👉 Computes a^-1 % MOD
// 👉 Works ONLY when MOD is prime
// 👉 Formula: a^(MOD-2) % MOD
//
// 👉 Use when:
//    - division under modulo
//    - nCr calculation
// ======================================================
ll modInverse(ll a) {
    return modExp(a, MOD - 2);
}


// ======================================================
// ⚡ PRECOMPUTE FACTORIALS + INVERSE FACTORIALS
// 👉 Makes nCr queries O(1)
//
// 👉 Use when:
//    - multiple nCr queries
//    - constraints up to 1e6
// ======================================================
void precompute() {
    fact[0] = 1;

    for (int i = 1; i < N; i++)
        fact[i] = (fact[i - 1] * i) % MOD;

    // inverse factorial using Fermat
    invFact[N - 1] = modInverse(fact[N - 1]);

    for (int i = N - 2; i >= 0; i--)
        invFact[i] = (invFact[i + 1] * (i + 1)) % MOD;
}


// ======================================================
// 🎯 nCr (COMBINATIONS)
// 👉 Formula: n! / (r! * (n-r)!)
// 👉 Using Fermat to handle division
//
// 👉 Use when:
//    - choosing items (order doesn't matter)
//    - subsets, probability, counting
// ======================================================
ll nCr(ll n, ll r) {
    if (r > n || r < 0) return 0;

    return (fact[n] * invFact[r] % MOD * invFact[n - r] % MOD);
}


// ======================================================
// 🎯 nPr (PERMUTATIONS)
// 👉 Formula: n! / (n-r)!
//
// 👉 Use when:
//    - order matters
//    - arrangements
// ======================================================
ll nPr(ll n, ll r) {
    if (r > n || r < 0) return 0;

    return (fact[n] * invFact[n - r]) % MOD;
}


// ======================================================
// 🔥 COMBINATIONS WITH REPETITION (STARS & BARS)
// 👉 Formula: C(n + k - 1, k - 1)
//
// 👉 Use when:
//    - distributing identical items
//    - problems like vowels string
// ======================================================
ll nCr_repetition(ll n, ll k) {
    return nCr(n + k - 1, k - 1);
}


// ======================================================
// ⚡ SIMPLE nCr (NO MOD, SMALL VALUES)
// 👉 Use only when n is small (<50)
// ======================================================
ll nCr_simple(ll n, ll r) {
    ll res = 1;

    for (int i = 0; i < r; i++) {
        res = res * (n - i ) / (i+1);
    }

    return res;
}


// ======================================================
// 🎯 MAIN
// ======================================================
int main() {

    precompute(); // MUST call before using nCr

    // Example usages:

    cout << nCr(5, 2) << endl;        // 10
    cout << nPr(5, 2) << endl;        // 20
    cout << nCr_repetition(2, 5) << endl; // vowels problem

    return 0;
}

//         Case	                        Formula	         When
// no repetition + order matters	      nPr          arrangements
// no repetition + no order	              nCr	        selection
// repetition + order matters	          k^n	       sequences 
// repetition + sorted	              C(n+k-1, k-1)	   stars & bars