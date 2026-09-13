#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    bool isPrime(int n)
    {
        if (n <= 1)
            return false;
        for (int i = 2; i * i <= n; i++)
        {
            if (n % i == 0)
                return false;
        }
        return true;
    }

public:
    void testPrimes(const vector<int> &nums)
    {
        for (int n : nums)
        {
            cout << "Is " << n << " prime? " << (isPrime(n) ? "Yes" : "No") << endl;
        }
    }
};

int main()
{
    Solution sol;

    // Sample test cases
    vector<int> testCases = {2, 3, 4, 5, 16, 17, 19, 20, 97, 99};

    sol.testPrimes(testCases);

    return 0;
}
