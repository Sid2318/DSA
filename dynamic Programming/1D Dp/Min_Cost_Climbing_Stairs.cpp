#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    int recur(int minCost, int node, vector<int>& cost){
        if(node >= cost.size()){
            return minCost;
        }

        minCost += cost[node];
        int oneStep = recur(minCost,node+1,cost);
        int twoStep = INT_MAX;
        if(node+1<cost.size()){
            twoStep = recur(minCost,node+2,cost);
        }

        return minCost = min(twoStep,oneStep);
    }

    int memo(vector<int>& dp,vector<int> cost,int i){
        if(i > cost.size() || i < 0){
            return 0;
        }
        if(dp[i] != 0){
            return dp[i];
        }

        return dp[i] = min(memo(dp,cost,i-1),memo(dp,cost,i-2)) + cost[i];
    }

    int tab(vector<int>& cost,int n){
        vector<int> dp(n);

        for(int i=0;i<n;i++){
            if(i<2){
                dp[i] = cost[i];
            }
            else{
                dp[i] = cost[i] + min(dp[i-1],dp[i-2]);
            }
        }

        return min(dp[n-1], dp[n-2]);
    }

    int opt(vector<int>& cost,int n){
        int prev1 = cost[0];
        int prev2 = cost[1];
        int curr = 0;

        if(n <= 2){
            return min(prev1, prev2);
        }
        for(int i=2; i<n; i++){
            curr = cost[i] + min(prev1, prev2);
            prev1 = prev2;
            prev2 = curr;
        }

        return min(prev1, prev2);
    }

public:
    int minCostClimbingStairs(vector<int>& cost) {
        int n = cost.size();
        
        // recursion
        // int a = recur(0,0,cost);
        // int b = recur(0,1,cost);
        // return min(a,b);

        // memoization
        // vector<int> dp(n,0);
        // return min(memo(dp,cost,n-1),memo(dp,cost,n-2));

        // tabulation
        // return tab(cost,n);

        // optimized
        return opt(cost,n);
    }
};

int main() {
    // Hardcoded test case
    vector<int> cost = {1, 100, 1, 1, 1, 100, 1, 1, 100, 1};

    Solution sol;
    int ans = sol.minCostClimbingStairs(cost);

    cout << "Minimum cost to reach the top: " << ans << endl;

    return 0;
}
