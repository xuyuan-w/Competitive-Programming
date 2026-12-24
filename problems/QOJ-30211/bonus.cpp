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
    vi siz(n,0),inv(n,1),p(n,1),ip(n,1),ans(n,0);
    vvi t(n);
    for(int i=1;i<n;i++)siz[fa[i]]++,t[fa[i]].pb(i);
    for(int i=2;i<n;i++)inv[i]=(ll)(mod-mod/i)*inv[mod%i]%mod;
    for(int i=1;i<n;i++)p[i]=(ll)inv[siz[fa[i]]]*p[fa[i]]%mod,ip[i]=(ll)siz[fa[i]]*ip[fa[i]]%mod;
    fill(all(siz),1);
    for(int i=n-1;i;i--)siz[fa[i]]+=siz[i];
    // vvi f(n,vi{1}),g(n);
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
    vi son(n,-1),per(n,0),dfn(n,0);
    for(int i=1;i<n;i++)(!~son[fa[i]]||siz[son[fa[i]]]<siz[i])&&(son[fa[i]]=i);
    [&,cnt=0](this auto&&self,int u)->void{
        per[cnt]=u,dfn[u]=cnt,cnt++;
        for(int v:t[u])self(v);
    }(0);
    auto getf=[&](int u,vi g){
        g.pb(0);
        for(int i=g.size()-1;i;i--)g[i]=(ll)g[i-1]*p[u]%mod*inv[i]%mod;
        g[0]=1;
        return g;
    };
    auto igetf=[&](int u,vi g){
        for(int i=1;i<g.size();i++)g[i-1]=(ll)g[i]*ip[u]%mod*i%mod;
        g.pop_back();
        return g;
    };
    auto dfs1=[&](int u)->vi{
        vvi f(siz[u],vi{1});
        for(int i=siz[u]-1,v=per[i+dfn[u]];i;i--,v=per[i+dfn[u]])if(siz[v]>1){
            f[dfn[fa[v]]-dfn[u]]=mul(f[dfn[fa[v]]-dfn[u]],getf(v,std::move(f[i])));
        }
        return std::move(f[0]);
    };
    auto f=dfs1(0);
    auto getg=[&](int u,vi g){
        for(int i=1;i<g.size();i++)g[i-1]=(ll)g[i]*p[u]%mod*inv[i]%mod;
        g.pop_back();
        return g;
    };
    auto g=vi(f.size(),1);
    for(int i=1;i<g.size();i++)g[i]=(ll)g[i-1]*i%mod;
    // cerr<<"JZCAKIOI\n";
    [&](this auto&&self,int u,vi f,vi g)->void{
        vi m{1};
        for(int v:t[u])if(siz[v]==1)ans[v]=(ll)imul(f,g)[0]*p[v]%mod;
        for(int v:t[u])if(v!=son[u]&&siz[v]>1){
            auto tmp=dfs1(v);
            self(v,tmp,getg(v,imul(div(f,getf(v,tmp)),g)));
            m=mul(m,getf(v,tmp));
        }
        if(~son[u]&&siz[son[u]]>1){
            auto ff=igetf(son[u],div(f,m)),gg=getg(son[u],imul(m,g));
            vi().swap(f),vi().swap(g),vi().swap(m);
            self(son[u],std::move(ff),std::move(gg));
        }
    }(0,f,g);
    return ans;
}