#include <bits/stdc++.h>
using namespace std;

using ll = long long;

class Solution
{
public:
    // Use vector instead of static array to avoid stack overflow
    vector<int> dp;

    // Print mask in binary form
    void printMask(int mask, int n)
    {
        for (int i = n - 1; i >= 0; i--)
        {
            cout << ((mask & (1 << i)) ? 1 : 0);
        }
    }

    // Recursive Game DP
    int recur(int n, int target, int mask)
    {

        cout << "\nState -> Mask = ";
        printMask(mask, n);
        cout << "  Target = " << target << "\n";

        // Base Case
        if (target <= 0)
        {
            cout << "Target reached → Current player LOSES\n";
            return 0;
        }

        // If already solved
        if (dp[mask] != -1)
        {
            cout << "Memo used → dp = " << dp[mask] << "\n";
            return dp[mask];
        }

        // Try every number
        for (int i = 0; i < n; i++)
        {

            // If number (i+1) unused
            if (!(mask & (1 << i)))
            {

                cout << "Trying pick: " << (i + 1) << "\n";

                int newMask = mask | (1 << i);

                // If opponent loses → current wins
                if (!recur(n, target - (i + 1), newMask))
                {

                    cout << "Pick " << (i + 1)
                         << " forces opponent to LOSE → WIN\n";

                    return dp[mask] = 1;
                }
            }
        }

        cout << "No winning move → LOSE\n";
        return dp[mask] = 0;
    }

    bool canIWin(int n, int desiredTotal)
    {

        ll sum = 1LL * n * (n + 1) / 2;

        if (desiredTotal == 0)
            return true;
        if (sum < desiredTotal)
            return false;

        if (sum == desiredTotal)
            return n % 2;

        // Initialize vector with appropriate size
        dp.assign(1 << n, -1);

        return recur(n, desiredTotal, 0);
    }
};

// ========================
// MAIN FUNCTION
// ========================
int main()
{

    // ⭐ READYMADE INPUT
    int maxChoosableInteger = 3;
    int desiredTotal = 4;

    cout << "Max Choosable Integer = " << maxChoosableInteger << endl;
    cout << "Desired Total = " << desiredTotal << endl;

    Solution obj;

    bool ans = obj.canIWin(maxChoosableInteger, desiredTotal);

    cout << "\nFinal Result: ";
    if (ans)
        cout << "Player 1 CAN WIN\n";
    else
        cout << "Player 1 CANNOT WIN\n";

    return 0;
}