#include <bits/stdc++.h>
using namespace std;

int recur(int i,vector<int>& v,int sum){
    if(i == 0){  // do this if number is like [ 0, 0 ,1 ] and we want to find sum =1
        if(sum == 0 && v[0] == 0){
            return 2;
        }
        if(sum == 0 || sum == v[0]){
            return 1;
        }
        return 0;
    }

    int notTake = recur(i-1,v,sum);
    int take =0;
    if(v[i]<=sum){
        take = recur(i-1,v,sum- v[i]);
    }

    return take + notTake;
}

int memo(int i,vector<int>& v,int sum,vector<vector<int>>& dp){
    if(sum == 0){
        return 1;
    }
    if(i == 0){
        return v[0] == sum;
    }

    if(dp[i][sum] != INT_MAX){
        return dp[i][sum];
    }

    int notTake = memo(i-1,v,sum,dp);
    int take =0;
    if(v[i]<=sum){
        take = memo(i-1,v,sum- v[i],dp);
    }

    return dp[i][sum] = take + notTake;
}

int tab(int n, vector<int>& v, int sum) {
    vector<vector<int>> dp(n, vector<int>(sum + 1, 0));

    // Base cases
    for (int i = 0; i < n; i++) dp[i][0] = 1;  // Empty subset = 1
    if (v[0] <= sum) dp[0][v[0]] = 1;

    for (int i = 1; i < n; i++) {
        for (int s = 1; s <= sum; s++) {
            int notTake = dp[i - 1][s];
            int take = 0;
            if (v[i] <= s) take = dp[i - 1][s - v[i]];
            dp[i][s] = (take + notTake);
        }
    }

    return dp[n - 1][sum];
}

int spaceOpt(int n, vector<int>& v, int sum) {
    vector<int> prev(sum + 1, 0), cur(sum + 1, 0);

    prev[0] = cur[0] = 1;  // Empty subset
    if (v[0] <= sum) prev[v[0]] = 1;

    for (int i = 1; i < n; i++) {
        cur[0] = 1; // sum=0 always 1 way
        for (int s = 1; s <= sum; s++) {
            int notTake = prev[s];
            int take = 0;
            if (v[i] <= s) take = prev[s - v[i]];
            cur[s] = (take + notTake) ;
        }
        prev = cur;
    }

    return prev[sum];
}

int main() {
    vector<int> arr = {2, 3, 5, 16, 8, 10};
    int sum = 10;
    int n = arr.size();
    
    //recur
    // cout<<recur(n-1,arr,sum);

    //memo
    // vector<vector<int>> dp(n, vector<int>(sum+1,INT_MAX));
    // cout<<memo(n-1,arr,sum,dp);

    //tab
    // cout<<tab(n,arr,sum);

    //opt
    cout<<spaceOpt(n,arr,sum);


    return 0;
}
