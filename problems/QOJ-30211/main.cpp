#include "fallen-star.h"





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

constexpr int mod=998244353;

vi solve(int n,vi fa){
    fa.insert(fa.begin(),-1);
    vi siz(n,0),inv(n,1),p(n,1),ans(n,0);
    for(int i=1;i<n;i++)siz[fa[i]]++;
    for(int i=2;i<n;i++)inv[i]=(ll)(mod-mod/i)*inv[mod%i]%mod;
    for(int i=1;i<n;i++)p[i]=(ll)inv[siz[fa[i]]]*p[fa[i]]%mod;
    vvi f(n,vi{1}),g(n);
    auto mul=[](const auto&a,const auto&b){
        vi c(a.size()+b.size()-1,0);
        for(int i=0;i<a.size();i++)for(int j=0;j<b.size();j++)c[i+j]=(c[i+j]+(ll)a[i]*b[j])%mod;
        return c;
    };
    auto div=[](const auto&a,const auto&b){
        int k=a.size()-b.size()+1;
        vi c(k,0);
        for(int i=0;i<k;i++)c[i]=a[i];
        for(int i=0;i<k;i++)for(int j=1;i+j<k&&j<b.size();j++)c[i+j]=(c[i+j]-(ll)c[i]*b[j])%mod;
        for(int&i:c)(i<0)&&(i+=mod);
        return c;
    };
    auto imul=[](const auto&b,const auto&c){
        vi a(c.size()-b.size()+1,0);
        for(int i=0;i<a.size();i++)for(int j=0;j<b.size();j++)a[i]=(a[i]+(ll)b[j]*c[i+j])%mod;
        return a;
    };
    auto getf=[&](int u){return views::iota(-1,(int)f[u].size())|views::transform([&,u](int x)->int{return x<0?1:(ll)f[u][x]*p[u]%mod*inv[x+1]%mod;});};
    auto getg=[&](int u,vi g){
        vi gg(g.begin()+1,g.end());
        for(int i=0;i<gg.size();i++)gg[i]=(ll)gg[i]*p[u]%mod*inv[i+1]%mod;
        return gg;
    };
    for(int i=n-1;~i;i--)if(siz[i]&&~fa[i])f[fa[i]]=mul(f[fa[i]],getf(i));
    g[0]=vi(f[0].size()+1,1);
    for(int i=1;i<g[0].size();i++)g[0][i]=(ll)g[0][i-1]*i%mod;
    for(int i=1;i<n;i++){
        if(siz[i])g[i]=getg(i,imul(div(f[fa[i]],getf(i)),g[fa[i]]));
        else ans[i]=(ll)imul(f[fa[i]],g[fa[i]])[0]*p[i]%mod;
    }
    return ans;
}