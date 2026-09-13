#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    int recur(int i, int j, string s, string t)
    {
        if (j < 0)
        {
            return 1;
        }
        if (i < 0)
        {
            return 0;
        }

        if (s[i] == t[j])
        {
            return recur(i - 1, j - 1, s, t) + recur(i - 1, j, s, t);
        }
        return recur(i - 1, j, s, t);
    }

    int memo(int i, int j, string s, string t, vector<vector<int>> &dp)
    {
        if (j == 0)
        {
            return 1;
        }
        if (i == 0)
        {
            return 0;
        }

        if (dp[i][j] != -1)
        {
            return dp[i][j];
        }

        if (s[i - 1] == t[j - 1])
        {
            return dp[i][j] =
                       memo(i - 1, j - 1, s, t, dp) + memo(i - 1, j, s, t, dp);
        }
        return dp[i][j] = memo(i - 1, j, s, t, dp);
    }

    int tab(int n1, int n2, string s, string t)
    {
        vector<vector<int>> dp(n1 + 1, vector<int>(n2 + 1, 0));

        for (int i = 0; i <= n1; i++)
        {
            dp[i][0] = 1;
        }

        // for (int i = 0; i <= n2; i++) {
        //     dp[0][i] = 0;
        // }

        for (int i = 1; i <= n1; i++)
        {
            for (int j = 1; j <= n2; j++)
            {
                if (s[i - 1] == t[j - 1])
                {
                    dp[i][j] = dp[i - 1][j - 1] + dp[i - 1][j];
                }
                else
                {
                    dp[i][j] = dp[i - 1][j];
                }
            }
        }

        return dp[n1][n2];
    }

    int opt(int n1, int n2, string s, string t)
    {
        vector<int> curr(n2 + 1, 0), prev(n2 + 1, 0);

        prev[0] = curr[0] = 1;

        for (int i = 1; i <= n1; i++)
        {
            for (int j = 1; j <= n2; j++)
            {
                if (s[i - 1] == t[j - 1])
                {
                    curr[j] = prev[j - 1] + prev[j];
                }
                else
                {
                    curr[j] = prev[j];
                }
            }
            prev = curr;
        }

        return prev[n2];
    }

    int opt2(int n1, int n2, string s, string t)
    {
        vector<int> prev(n2 + 1, 0), curr(n2 + 1, 0);
        prev[0] = 1; // Base case

        for (int r = 1; r <= n1; r++)
        {
            curr[0] = 1; // Reset base case for each row
            for (int c = 1; c <= n2; c++)
            {
                if (s[r - 1] == t[c - 1])
                    curr[c] = (long long)prev[c - 1] + prev[c];
                else
                    curr[c] = prev[c];
            }
            prev.swap(curr);
        }

        return prev[n2];
    }

public:
    int numDistinct(string s, string t)
    {
        int n1 = s.size(), n2 = t.size();
        return opt2(n1, n2, s, t); // Using space-optimized 1D DP
    }
};

int main()
{
    Solution sol;

    vector<pair<string, string>> tests = {
        {"rabbbit", "rabbit"},
        {"babgbag", "bag"},
        {"aaaaa", "aa"},
        {"abcde", "ace"},
        {"aaaaaaaaaaaaaaaaaaaaaaaaaa", "aaaaa"}};

    for (auto &test : tests)
    {
        string s = test.first;
        string t = test.second;
        cout << "s = \"" << s << "\", t = \"" << t << "\"\n";
        cout << "Distinct Subsequences = " << sol.numDistinct(s, t) << "\n";
        cout << "--------------------------------------\n";
    }

    return 0;
}
