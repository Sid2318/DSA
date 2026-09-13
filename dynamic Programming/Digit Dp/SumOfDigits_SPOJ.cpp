// For a pair of integers a and b, the digit sum of the interval [a, b] is defined as the sum of all digits occurring in all numbers between (and including) a and b. For example, the digit sum of [28, 31] can be calculated as:

//                2+8  +  2+9  +  3+0  +  3+1 = 28
// Given the numbers a and b, calculate the digit sum of [a, b].

// Example
// Input:
// 3
// 0 10
// 28 31
// 1234 56789

// Output:
// 46
// 28
// 1128600

// Why We Usually Need leadingZeros 🧠
// We need leadingZeros when:
// ✅ number validity changes because of leading 0s.
// Example:
// excluding number 0
// counting exact digit lengths
// avoiding numbers like 00012
// handling empty numbers


#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define pb push_back
#define all(x) (x).begin(), (x).end()

ll dp[20][2][200];

ll dfs(ll p, ll t, string& s,ll sum){
    if(p == s.size()){
        return sum;
    }

    if(dp[p][t][sum] != -1) return dp[p][t][sum];

    ll ans =0;
    ll limit;
    if(t)   limit = s[p]-'0';
    else    limit = 9;

    for(int d=0;d<=limit;d++){
        ll nt = (t && d == limit);

        ans += dfs(p+1,nt,s,sum+d);
    }

    return dp[p][t][sum] = ans;
}

ll solve(ll x){
    string s = to_string(x);
    memset(dp,-1,sizeof(dp));
    return dfs(0,1,s,0);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll x,y;
    cin>>x>>y;

    cout<<solve(y)-solve(x-1)<<endl;
    
    return 0;
}

