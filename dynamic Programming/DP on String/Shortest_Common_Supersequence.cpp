#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    string recur1(int i, int j, string &s1, string &s2,
                  vector<vector<string>> &dp)
    {
        if (i < 0)
            return s2.substr(0, j + 1);
        if (j < 0)
            return s1.substr(0, i + 1);

        if (dp[i][j] != "")
            return dp[i][j];

        if (s1[i] == s2[j])
        {
            dp[i][j] = recur1(i - 1, j - 1, s1, s2, dp) + s1[i];
        }
        else
        {
            string op1 = recur1(i - 1, j, s1, s2, dp) + s1[i];
            string op2 = recur1(i, j - 1, s1, s2, dp) + s2[j];
            dp[i][j] = (op1.size() < op2.size()) ? op1 : op2;
        }
        return dp[i][j];
    }

    int memo(int i, int j, string &s1, string &s2, vector<vector<int>> &dp)
    {
        if (i == 0 || j == 0)
            return 0;

        if (dp[i][j] != -1)
            return dp[i][j];

        if (s1[i - 1] == s2[j - 1])
            return dp[i][j] = 1 + memo(i - 1, j - 1, s1, s2, dp);

        return dp[i][j] =
                   max(memo(i, j - 1, s1, s2, dp), memo(i - 1, j, s1, s2, dp));
    }

    void tab(int n1, int n2, string &s1, string &s2, vector<vector<int>> &dp)
    {
        for (int i = 0; i <= n1; i++)
            dp[i][0] = 0;
        for (int j = 0; j <= n2; j++)
            dp[0][j] = 0;

        for (int i = 1; i <= n1; i++)
        {
            for (int j = 1; j <= n2; j++)
            {
                if (s1[i - 1] == s2[j - 1])
                {
                    dp[i][j] = 1 + dp[i - 1][j - 1];
                }
                else
                {
                    dp[i][j] = max(dp[i][j - 1], dp[i - 1][j]);
                }
            }
        }
    }

    string printSuperSequence(int n1, int n2, string &s1, string &s2,
                              vector<vector<int>> &dp)
    {
        string ans = "";
        int i = n1, j = n2;

        while (i > 0 && j > 0)
        {
            if (s1[i - 1] == s2[j - 1])
            {
                ans += s1[i - 1];
                i--;
                j--;
            }
            else if (dp[i - 1][j] > dp[i][j - 1])
            {
                ans += s1[i - 1];
                i--;
            }
            else
            {
                ans += s2[j - 1];
                j--;
            }
        }

        while (i > 0)
        {
            ans += s1[i - 1];
            i--;
        }

        while (j > 0)
        {
            ans += s2[j - 1];
            j--;
        }

        reverse(ans.begin(), ans.end());
        return ans;
    }

public:
    string shortestCommonSupersequence(string str1, string str2)
    {
        int n1 = str1.size();
        int n2 = str2.size();

        // mine recur
        //  vector<vector<string>> dp(n1, vector<string>(n2, ""));
        //  return recur(n1 - 1, n2 - 1, str1, str2, dp);

        // we can't do by recur .. we need matrix so lets  do by others
        vector<vector<int>> dp(n1 + 1, vector<int>(n2 + 1, -1));
        // int ls = memo(n1, n2, str1, str2, dp);
        tab(n1, n2, str1, str2, dp);

        return printSuperSequence(n1, n2, str1, str2, dp);
    }
};

// ----------------- MAIN FUNCTION -----------------
int main()
{
    Solution sol;

    // Ready-made test cases 👇
    vector<pair<string, string>> tests = {
        {"abac", "cab"},
        {"brute", "groot"},
        {"pear", "sea"},
        {"AGGTAB", "GXTXAYB"},
        {"HELLO", "GEEK"}};

    for (auto &[s1, s2] : tests)
    {
        cout << "Input:  str1 = \"" << s1 << "\", str2 = \"" << s2 << "\"\n";
        cout << "Output: " << sol.shortestCommonSupersequence(s1, s2) << "\n";
        cout << "--------------------------------------\n";
    }

    return 0;
}
