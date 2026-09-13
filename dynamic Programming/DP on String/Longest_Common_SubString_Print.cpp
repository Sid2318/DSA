#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    // 1️⃣ Recursion (inefficient, for understanding)
    int recur(int i1, int i2, string s1, string s2, int count) {
        if (i1 == 0 || i2 == 0) return count;

        if (s1[i1 - 1] == s2[i2 - 1]) {
            count = recur(i1 - 1, i2 - 1, s1, s2, count + 1);
        }

        int c1 = recur(i1 - 1, i2, s1, s2, 0);
        int c2 = recur(i1, i2 - 1, s1, s2, 0);

        return max({count, c1, c2});
    }

    // 2️⃣ Memoization (top-down)
    int memo(int i1, int i2, string s1, string s2, vector<vector<int>>& dp, int& maxLen) {
        if (i1 == 0 || i2 == 0) return 0;

        if (dp[i1][i2] != -1) return dp[i1][i2];

        if (s1[i1 - 1] == s2[i2 - 1]) {
            dp[i1][i2] = 1 + memo(i1 - 1, i2 - 1, s1, s2, dp, maxLen);
            maxLen = max(maxLen, dp[i1][i2]);
        } else {
            dp[i1][i2] = 0;
        }

        // call memoization for other possibilities
        memo(i1 - 1, i2, s1, s2, dp, maxLen);
        memo(i1, i2 - 1, s1, s2, dp, maxLen);

        return dp[i1][i2];
    }

    // 3️⃣ Tabulation (bottom-up)
    int tab(string s1, string s2, int n1, int n2) {
        vector<vector<int>> dp(n1 + 1, vector<int>(n2 + 1, 0));
        int maxLen = 0;

        for (int i = 1; i <= n1; i++) {
            for (int j = 1; j <= n2; j++) {
                if (s1[i - 1] == s2[j - 1]) {
                    dp[i][j] = 1 + dp[i - 1][j - 1];
                    maxLen = max(maxLen, dp[i][j]);
                } else {
                    dp[i][j] = 0;
                }
            }
        }

        return maxLen;
    }

    // 4️⃣ Space Optimized (O(n2) space)
    int opt(string s1, string s2, int n1, int n2) {
        vector<int> prev(n2 + 1, 0), curr(n2 + 1, 0);
        int maxLen = 0;

        for (int i = 1; i <= n1; i++) {
            for (int j = 1; j <= n2; j++) {
                if (s1[i - 1] == s2[j - 1]) {
                    curr[j] = 1 + prev[j - 1];
                    maxLen = max(maxLen, curr[j]);
                } else {
                    curr[j] = 0;
                }
            }
            prev = curr;
        }

        return maxLen;
    }

public:
    // 🔹 Print actual substring
    string printLCSstring(string s1, string s2) {
        int n1 = s1.size(), n2 = s2.size();
        vector<vector<int>> dp(n1 + 1, vector<int>(n2 + 1, 0));

        int maxLen = 0;
        int endIdx = 0; // where substring ends in s1

        for (int i = 1; i <= n1; i++) {
            for (int j = 1; j <= n2; j++) {
                if (s1[i - 1] == s2[j - 1]) {
                    dp[i][j] = 1 + dp[i - 1][j - 1];
                    if (dp[i][j] > maxLen) {
                        maxLen = dp[i][j];
                        endIdx = i - 1;
                    }
                } else {
                    dp[i][j] = 0;
                }
            }
        }

        if (maxLen == 0) return ""; // no common substring
        return s1.substr(endIdx - maxLen + 1, maxLen);
    }

    // 🧮 Choose approach to run
    int longestCommonSubstring(string text1, string text2) {
        int n1 = text1.size();
        int n2 = text2.size();

        // recur
        // return recur(n1, n2, text1, text2, 0);

        // memo
        // vector<vector<int>> dp(n1 + 1, vector<int>(n2 + 1, -1));
        // int maxLen = 0;
        // memo(n1, n2, text1, text2, dp, maxLen);
        // return maxLen;

        // tab
        // return tab(text1, text2, n1, n2);

        // opt
        return opt(text1, text2, n1, n2);
    }
};

int main() {
    Solution sol;

    string text1 = "abecdf";
    string text2 = "zbcdf";

    cout << "Text1: " << text1 << endl;
    cout << "Text2: " << text2 << endl;

    int len = sol.longestCommonSubstring(text1, text2);
    cout << "Longest Common Substring length: " << len << endl;

    string substring = sol.printLCSstring(text1, text2);
    cout << "Longest Common Substring: " << substring << endl;

    return 0;
}
