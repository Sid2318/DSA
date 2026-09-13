#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    bool check(string p, string s)
    {
        int i = 0;
        int j = 0;
        int mismatch = 0;
        while (i < p.size() && j < s.size())
        {
            if (p[i] == s[j])
            {
                i++;
            }
            else
            {
                mismatch++;
            }
            j++;
        }

        if ((mismatch == 1 && j == s.size()) ||
            (mismatch == 0 && j == s.size() - 1))
        {
            return true;
        }
        return false;
    }

    // see this... how to sort with custom comparator
    static bool comp(string &a, string &b)
    {
        return a.size() < b.size();
    }

public:
    int longestStrChain(vector<string> &words)
    {
        int n = words.size();
        sort(words.begin(), words.end(), comp); // this
        int maxi = 1;
        int lastIdx = 0;
        vector<int> dp(n, 1), hash(n);

        for (int i = 0; i < n; i++)
        {
            hash[i] = i;
            for (int prev = 0; prev < i; prev++)
            {
                if (words[prev].size() + 1 == words[i].size() &&
                    check(words[prev], words[i]) && dp[i] < dp[prev] + 1)
                {
                    hash[i] = prev;
                    dp[i] = dp[prev] + 1;
                }
            }
            if (maxi < dp[i])
            {
                maxi = dp[i];
                lastIdx = i;
            }
        }

        // ----- if wanna print the longest string chain -----
        // vector<string> ans(maxi);
        // ans[0] = words[hash[lastIdx]];
        // int i =1;
        // while(hash[lastIdx] != lastIdx)
        // {
        //     ans[i++] = words[hash[lastIdx]];
        //     lastIdx = hash[lastIdx];
        // }

        // reverse(ans.begin(),ans.end());
        // return ans;

        return maxi;
    }
};

int main()
{
    // Ready-made input
    vector<string> words = {"a", "b", "ba", "bca", "bda", "bdca"};

    Solution obj;
    cout << obj.longestStrChain(words) << endl;

    return 0;
}
