#include "two-sort.h"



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

template<typename T=int>
constexpr T inf=1e9;

template<>
constexpr pii inf<pii>{1e9,1e9};

template<typename T=int>
struct BIT:vector<T>{
    using vector<T>::vector;
    void add(int x,T y){for(;x;x&=x-1)chkmin((*this)[x],y);}
    T ask(int x){T y=inf<T>;for(;x<this->size();x+=x&-x)chkmin(y,(*this)[x]);return y;}
};

vi solve(int n,int m,vi a,vi b){
    for(int&i:a)i--;
    for(int&i:b)i--;
    auto getans=[](const vi&a,const vi&b)->pair<int,vi>{
        // cerr<<"JZCAKIOI\n";
        int n=a.size(),m=b.size();
        vi p(n+m),w(n+m);
        for(int i=0;i<n;i++)p[a[i]]=i,w[a[i]]=0;
        for(int i=0;i<m;i++)p[b[i]]=i,w[b[i]]=1;
        BIT<pii>t(m+1,inf<pii>);
        vpi f(m+1,inf<pii>),g(m+1,inf<pii>);
        for(int i=n+m-1,c=n,j;~i;c-=!w[i--])if(w[i])
            j=p[i],g[j+1]=t.ask(j+1),f[j+1]=min(mkp(c,-1),g[j+1]),f[j+1].fi--,t.add(j+1,mkp(f[j+1].fi,j+1));//,cerr<<f[j+1].fi<<'\n';
        g[0]=t.ask(1),f[0]=min(mkp(0,-1),g[0]),f[0].fi--;
        auto ans=mkp(inf<>,make_tuple(0,0,0));
        // for(int i=0;i<=m;i++)cerr<<f[i].fi<<' ';cerr<<'\n';
        for(int i=0,m1=-1,m2=-1,c1=0,l=1;i<=n+m;i++){
            // cerr<<i<<' '<<m1<<' '<<m2<<' '<<l<<' '<<n+m-i+f[m2+1].fi+1-c1<<'\n';
            chkmin(ans,mkp(n+m-i+(l?f[m2+1].fi+1:g[m2+1].fi)-c1,make_tuple(i,m2+1,l)));
            c1+=!w[i],l=w[i];
            int&x=w[i]?m2:m1;
            if(x>p[i])break;
            x=p[i];
        }
        auto[x,y,z]=ans.se;
        // cerr<<ans.fi<<' '<<x<<' '<<y<<' '<<z<<'\n';
        vi flg(n+m,1);
        for(int i=0;i<x;i++)flg[i]=0;
        if((z?f:g)[y].se!=-1)y=(z?f:g)[y].se,flg[b[y-1]]=0;
        while(f[y].se!=-1)y=f[y].se,flg[b[y-1]]=0;
        if(y)for(int i=0;i<b[y-1];i++)if(!w[i])flg[i]*=2;
        vi res;
        for(int i=0;i<n+m;i++)for(int j=0;j<flg[i];j++)res.pb(i);
        // for(int i:flg)cerr<<i<<' ';cerr<<'\n';
        assert(res.size()==ans.fi);
        return mkp(ans.fi,std::move(res));
    };
    auto ans=min(getans(a,b),getans(b,a));
    // auto ans=getans(a,b);
    ranges::for_each(ans.se,[](int&x){x++;});
    return ans.se;
}