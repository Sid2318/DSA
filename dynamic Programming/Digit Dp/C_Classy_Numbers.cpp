#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define fastio ios::sync_with_stdio(false); cin.tie(nullptr);

ll dp[20][2][2][20];

ll dfs(ll p, ll t, ll lz, string& s,ll cnt){
    if(p == s.size()){
        if(cnt > 3) return 0;
        return 1;
    }

    if(dp[p][t][lz][cnt] != -1)  return dp[p][t][lz][cnt];

    ll ans =0;
    ll limit;
    if(t)   limit = s[p]-'0';
    else    limit = 9;

    for(int d=0;d<=limit;d++){
        ll nt = (t && d==s[p]-'0');
        ll nlz = (lz && d==0);
        ll ncnt = cnt;

        if(d != 0)  ncnt++;
        ans += dfs(p+1,nt,nlz,s,ncnt);
    }

    return dp[p][t][lz][cnt]=ans;
}

ll calc(string &s)
{
    memset(dp,-1,sizeof(dp));

    return dfs(0,1,1,s,0);
}

ll solve(){
    ll a,b;
    cin>>a>>b;

    memset(dp,-1,sizeof(dp));
    string x = to_string(b);
    string y = to_string(a-1);

    return calc(x) - calc(y);
}

int main(){
    fastio;

    ll t;
    cin>>t;
    while(t--){
        cout<<solve()<<endl;
    }
    return 0;
}
