#include <bits/stdc++.h>
using namespace std;

/*
====================================================
 PART 1: FIND ALL FACTORS (DIVISORS)
====================================================
*/

vector<int> getFactors(int n) {
    vector<int> factors;

    for(int i = 1; i * i <= n; i++) {

        if(n % i == 0) {

            factors.push_back(i);

            if(i != n / i) {
                factors.push_back(n / i);
            }
        }
    }

    sort(factors.begin(), factors.end());
    return factors;
}


/*
====================================================
 PART 2: PRIME FACTORIZATION
====================================================
*/

map<int,int> getPrimeFactors(int n) {
    map<int,int> mp;

    for(int i = 2; i * i <= n; i++) {
        while(n % i == 0) {
            mp[i]++;
            n /= i;
        }
    }

    if(n > 1) {
        mp[n]++;
    }

    return mp;
}


/*
====================================================
 PART 3: GENERATE MULTIPLES
====================================================
*/

vector<int> getMultiples(int x, int n) {
    vector<int> multiples;

    for(int i = x; i <= n; i += x) {
        multiples.push_back(i);
    }

    return multiples;
}


/*
====================================================
 PART 4: COUNT MULTIPLES
====================================================
*/

int countMultiples(int x, int n) {
    return n / x;
}


/*
====================================================
 MAIN FUNCTION (HARDCODED VALUES)
====================================================
*/

int main() {

    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // 🔥 Hardcoded values
    int n = 36;      // for factors & prime factors
    int x = 3;       // for multiples
    int limit = 15;  // upper limit

    // ===== FACTORS =====
    cout << "Factors of " << n << ":\n";
    vector<int> factors = getFactors(n);
    for(int f : factors) {
        cout << f << " ";
    }
    cout << "\n";

    // ===== PRIME FACTORS =====
    cout << "\nPrime Factors of " << n << ":\n";
    map<int,int> pf = getPrimeFactors(n);
    for(auto p : pf) {
        cout << p.first << " -> " << p.second << "\n";
    }

    // ===== MULTIPLES =====
    cout << "\nMultiples of " << x << " up to " << limit << ":\n";
    vector<int> multiples = getMultiples(x, limit);
    for(int m : multiples) {
        cout << m << " ";
    }
    cout << "\n";

    // ===== COUNT MULTIPLES =====
    cout << "\nCount of multiples of " << x << " up to " << limit << ":\n";
    cout << countMultiples(x, limit) << "\n";

    return 0;
}