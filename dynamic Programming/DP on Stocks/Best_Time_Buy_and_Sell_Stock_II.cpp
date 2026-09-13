#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    int recur(int i, int buy, vector<int> &prices, int n)
    {
        if (i == n)
        {
            return 0;
        }

        int profit = 0;
        if (buy)
        {
            profit += max(-prices[i] + recur(i + 1, 0, prices, n), // take
                          0 + recur(i + 1, 1, prices, n)           // not take
            );
        }
        else
        {
            profit += max(+prices[i] + recur(i + 1, 1, prices, n), // sell
                          0 + recur(i + 1, 0, prices, n)           // not sell
            );
        }

        return profit;
    }

    // TC = O(n*2)
    int memo(int i, int buy, vector<int> &prices, int n,
             vector<vector<int>> &dp)
    {
        if (i == n)
        {
            return 0;
        }

        if (dp[i][buy] != -1)
        {
            return dp[i][buy];
        }

        int profit = 0;
        if (buy)
        {
            profit += max(-prices[i] + memo(i + 1, 0, prices, n, dp), // take
                          0 + memo(i + 1, 1, prices, n, dp)           // not take
            );
        }
        else
        {
            profit += max(+prices[i] + memo(i + 1, 1, prices, n, dp), // sell
                          0 + memo(i + 1, 0, prices, n, dp)           // not sell
            );
        }

        return dp[i][buy] = profit;
    }

    int tab(vector<int> &prices, int n)
    {
        vector<vector<int>> dp(n + 1, vector<int>(2, 0));
        dp[n][1] = dp[n][0] = 0;

        for (int i = n - 1; i >= 0; i--)
        {
            for (int buy = 0; buy <= 1; buy++)
            {
                int profit = 0;
                if (buy)
                {
                    profit += max(-prices[i] + dp[i + 1][0], // take
                                  0 + dp[i + 1][1]           // not take
                    );
                }
                else
                {
                    profit += max(+prices[i] + dp[i + 1][1], // sell
                                  0 + dp[i + 1][0]           // not sell
                    );
                }

                dp[i][buy] = profit;
            }
        }

        // remove loop
        // for (int i = n - 1; i >= 0; i--) {
        //         dp[i][1] = max(-prices[i] + dp[i + 1][0], // buy
        //                        0 + dp[i + 1][1]); // not buy
           
        //         dp[i][0] += max(+prices[i] + dp[i + 1][1] - fee, // sell
        //                         0 + dp[i + 1][0]);               // not sell
        // }
    }

    return dp[0][1];
}

int
opt(vector<int> &prices, int n)
{
    vector<int> ahead(2, 0), curr(2, 0);
    ahead[1] = ahead[0] = 0;

    for (int i = n - 1; i >= 0; i--)
    {
        for (int buy = 0; buy <= 1; buy++)
        {
            int profit = 0;
            if (buy)
            {
                profit += max(-prices[i] + ahead[0], // take
                              0 + ahead[1]           // not take
                );
            }
            else
            {
                profit += max(+prices[i] + ahead[1], // sell
                              0 + ahead[0]           // not sell
                );
            }
            curr[buy] = profit;
        }
        ahead = curr;
    }
    return curr[1];
}

int opt2(vector<int> &prices, int n)
{
    int aheadBuy = 0;
    int aheadNotBuy = 0;
    int currBuy = 0;
    int currNotBuy = 0;

    for (int i = n - 1; i >= 0; i--)
    {
        // If you can buy
        currBuy = max(-prices[i] + aheadNotBuy, 0 + aheadBuy);

        // If you cannot buy (must sell)
        currNotBuy = max(+prices[i] + aheadBuy, 0 + aheadNotBuy);

        aheadBuy = currBuy;
        aheadNotBuy = currNotBuy;
    }

    return aheadBuy;
}

public:
int maxProfit(vector<int> &prices)
{
    int n = prices.size();

    // recur
    //  return recur(0,1,prices,n);

    // memo
    //  vector<vector<int>> dp(n,vector<int>(2,-1));
    //  return memo(0,1,prices,n,dp);

    // tab
    //  return tab(prices, n);

    // opt
    //  return opt(prices, n);

    // opt
    return opt2(prices, n);
}
}
;

int main()
{
    Solution sol;

    // ✅ Example input
    vector<int> prices = {7, 1, 5, 3, 6, 4};

    cout << "Stock Prices: ";
    for (int p : prices)
        cout << p << " ";
    cout << endl;

    int ans = sol.maxProfit(prices);
    cout << "Maximum Profit: " << ans << endl;

    return 0;
}
