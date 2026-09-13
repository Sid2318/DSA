// Your task is to count the number of integers between a and b where no two adjacent digits are the same.
// Input
// The only input line has two integers a and b.
// Output
// Print one integer: the answer to the problem.
// Constraints

// 0 <= a <= b <= 10^{18}

// Example
// Input:
// 123 321

// Output:
// 171

//----------------------------------------------------------------------

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define fastio ios::sync_with_stdio(false); cin.tie(nullptr);

vector<ll> digits;
ll dp[20][11][2][2]; // dp[pos][prev][tight][leadingZero]

ll dfs(ll pos, ll prev, ll tight, ll leadingZero){
    if(pos == digits.size())     return 1;

    if(dp[pos][prev][tight][leadingZero] != -1)
        return dp[pos][prev][tight][leadingZero];
    
    ll ans =0;

    ll limit;
    if(tight){ // can't take next
        limit = digits[pos];
    }
    else{
        limit = 9; // free
    }

    //try all digits
    for(int digi =0; digi<= limit;digi++){

        //if number has alreadyStarted
        if(!leadingZero){
            if(digi == prev)    continue;
        }

        //update states
        ll nextTight = (tight & (digi == limit));
        ll nextLeadingZero = (leadingZero && digi==0);

        ll nextPrev;

        //still leading zeros
        if(nextLeadingZero){
            nextPrev = 10;
        }
        else{
            nextPrev = digi;
        }

        ans += dfs(pos+1,nextPrev,nextTight,nextLeadingZero);
    }

    return dp[pos][prev][tight][leadingZero] = ans;
}

ll countUpto(ll x){
    if(x<0) return 0;

    digits.clear();

    // special case
    if(x == 0){
        digits.pb(0);
    }

    //convert number into digits 
    while(x>0){
        digits.pb(x%10);
        x /= 10;
    }

    reverse(all(digits));

    memset(dp, -1, sizeof(dp));

    //prev 10 = no previous digit
    return dfs(0,10,1,1);
}

int main(){
    fastio;

    ll a,b;
    cin>>a>>b;

    cout<<countUpto(b)-countUpto(a-1);
    return 0;
}
