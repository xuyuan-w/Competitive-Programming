#include <bits/stdc++.h>
#include <cassert>
// #define int ll
using namespace std;

#define redirect(a) freopen(#a".in", "r", stdin), freopen(#a".out", "w", stdout)
#define all(a) ::begin(a),::end(a)
#define fastio ios::sync_with_stdio(false), cin.tie(0), cout.tie(0)
#define pb push_back
#define eb emplace_back
#define mkp make_pair
#define fi first
#define se second
#define LB lower_bound
#define UB upper_bound

using ll=long long;
using ull=unsigned long long;
#if defined _WIN64 or not defined _WIN32
using i128=__int128;
using u128=unsigned __int128;
#endif
using ld=long double;
using vi=vector<int>;
using vvi=vector<vi>;
using pii=pair<int,int>;
using vpi=vector<pii>;
using tiii=tuple<int,int,int>;
using ai3=array<int,3>;
using ai4=array<int,4>;
template<typename _T1,typename _T2>
inline bool chkmin(_T1&x,const _T2&y){if(y<x)return x=y,1;else return 0;}
template<typename _T1,typename _T2>
inline bool chkmax(_T1&x,const _T2&y){if(y>x)return x=y,1;else return 0;}

constexpr bool MULTIPLE_TESTS = 0;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve(int _Tid) {
    int n;
    cin>>n;
    int k=(1<<(n+1))+1;
    vector<vpi>g(k);
    for(int i=0;i<n;i++)for(int s=0;s<1<<n;s++)if(~s>>i&1){
        int u=s<<1,v=(s|1<<i)<<1|1;
        g[u].eb(v,i),g[v].eb(u,i);
    }
    for(int i=0;i<k-1;i++)if(g[i].size()&1)g[i].eb(k-1,-1),g[k-1].eb(i,-1);
    vvi ans(n,vi(1<<n,-1));
    vi vv(k,0);
    auto chk=[&](int u,int v,int i)->bool{
        if(u<k-1&&v<k-1){
            if(ans[i][u>>1]==-1)return ans[i][u>>1]=ans[i][v>>1]=(u>v),1;
            else return 0;
        }else{
            int tmp=vv[min(u,v)];
            vv[min(u,v)]=1;
            return !tmp;
        }
    };
    auto dfs=[&](this auto&&self,int u)->void{
        while(g[u].size()){
            auto[v,i]=g[u].back();
            g[u].pop_back();
            if(chk(u,v,i))self(v);
        }
    };
    for(int i=0;i<k;i++)dfs(i);
    for(int i=n-1;~i;i--){
        for(int j=0;j<1<<n;j++)if(j>>i&1)cout<<(ans[i][j]?'B':'C');
        // for(int j=0;j<1<<n;j++)if(j>>i&1)cout<<ans[i][j]<<' ';
        cout<<'\n';
    }
}

signed main() {
    // redirect();
    auto _Tbe = chrono::steady_clock::now();
    fastio;
    // precalc();
    int T = 1;
    if constexpr (MULTIPLE_TESTS) cin >> T;
    for (int _ = 1; _ <= T; _++) solve(_);
    auto _Ted = chrono::steady_clock::now();
    // cerr<<"Used time: "<<chrono::duration_cast<chrono::milliseconds>(_Ted - _Tbe).count()<<"ms\n";
    return 0;
}