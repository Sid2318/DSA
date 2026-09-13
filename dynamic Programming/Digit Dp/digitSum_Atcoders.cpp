// Problem Statement
// The digit sum of a positive integer n is defined as the sum of the digits when n is represented in decimal. For example, the digit sum of 2026 is 
// 2+0+2+6=10.

// Find the number of positive integers not exceeding N whose digit sum is K or multiple of k.

// Constraints
// 1≤N,K≤10 
// 5

// Sample Input 1
// 30 4
// Sample Output 1
// 6
// Among the positive integers not exceeding 30, there are three integers whose digit sum is 
// 4: 4,13,22,8,17,26


#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define pb push_back
#define all(x) (x).begin(), (x).end()

ll dp[20][2][2][200];

ll dfs(ll p, ll t, ll lz, string& s, ll sum, ll ns){
    if(p == s.size()){
        if(ns%sum == 0)   return 1;   // valid if digit sum divisible by K
        return 0;
    }   

    if(dp[p][t][lz][ns] != -1)
        return dp[p][t][lz][ns];

    ll ans =0;
    ll limit;
    if(t)   limit = s[p]-'0';
    else        limit = 9;

    for(int digit=0;digit<=limit;digit++){
        ll nt = (t && digit==s[p]-'0');
        ll nlz = (lz && digit == 0);

        ll nns = ns+digit;
        ans += dfs(p+1,nt,nlz,s,sum,nns);
    }

    return dp[p][t][lz][ns] = ans;
}

ll solve(ll n, ll sum){
    string s = to_string(n);
    memset(dp,-1,sizeof(dp));
    return dfs(0,1,1,s,sum,0) - 1; //not including 0
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n,sum;
    cin>>n>>sum;

    cout<<solve(n,sum)<<endl;
    
    return 0;
}