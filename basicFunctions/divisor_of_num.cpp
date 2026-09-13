#include <bits/stdc++.h>
using namespace std;

// ⏱ Time Complexity: O(√n)
// 💾 Space Complexity: O(√n)  (for storing divisors)

int main()
{
    int n = 36; // sample input

    vector<int> divisors;

    // -------- Find ALL divisors --------
    for (int i = 1; i * i <= n; i++)
    {
        if (n % i == 0)
        {
            divisors.push_back(i);
            if (i != n / i)
                divisors.push_back(n / i);
        }
    }

    cout << "All divisors: ";
    for (int d : divisors)
        cout << d << " ";
    cout << endl;

    // -------- Find ANY one divisor --------
    bool found = false;
    for (int i = 2; i * i <= n; i++)
    {
        if (n % i == 0)
        {
            cout << "Any divisor found: " << i << " and " << n / i << endl;
            found = true;
            break;
        }
    }

    if (!found)
        cout << "No divisor found (number is prime)" << endl;

    return 0;
}
