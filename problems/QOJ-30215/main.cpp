// #include "compressible.h"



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

vector<ll>solve(int n,int q,vi a,vi l,vi r) {
    for(int&i:l)i++;
    for(int&i:r)i++;
    a.insert(a.begin(),0);
    a.pb(n+1);
    n+=2;
    struct Node{
        int vl,vr,tp;
        int fa;
        Node(){};
        Node(int vl,int vr,int tp):vl(vl),vr(vr),tp(tp),fa(-1){}
    };
    vector<ll>ans(q,0);
    vvi t;
    vi st;
    vector<Node>b;
    b.reserve(n*2);
    vi id(n,-1);
    // for(int i=0;i<n;i++)b.eb(a[i],a[i],0),id[i]=i;
    auto chk=[&](int x,int y){return b[x].vr==b[y].vl-1||b[y].vr==b[x].vl-1;};
    auto merge=[&](int x,int y)->int{
        int tp=b[x].vl<b[y].vl?1:2;
        if(b[x].vr!=b[y].vl-1)swap(x,y);
        if(b[x].tp==tp)return b[x].vr=b[y].vr,b[y].fa=x,x;
        if(b[y].tp==tp)return b[y].vl=b[x].vl,b[x].fa=y,y;
        return b.eb(b[x].vl,b[y].vr,tp),b[x].fa=b[y].fa=b.size()-1;
    };
    for(int i=0;i<n;i++){
        // cerr<<i<<' '<<a[i]<<'\n';
        b.eb(a[i],a[i],0),id[i]=b.size()-1;
        st.pb(id[i]);
        while(st.size()>1&&chk(st.rbegin()[1],st.back())){
            int x=merge(st.rbegin()[1],st.back());
            st.pop_back(),st.pop_back();
            st.pb(x);
        }
    }
    // cerr<<"JZCAKIOI\n";
    b.eb(0,n-1,-1);
    for(auto i:st)b[i].fa=b.size()-1;
    int m=b.size();
    // for(int i=0;i<m;i++)cerr<<i<<' '<<b[i].vl<<' '<<b[i].vr<<' '<<b[i].tp<<' '<<b[i].fa<<'\n';
    t.resize(m);
    for(int i=0;i<m;i++)if(~b[i].fa)t[b[i].fa].pb(i);
    vi son(m,-1);
    vi siz(m,1);
    vector<ll> sm(m,0),ls(m,0),rs(m,0),bs(m,0);
    vi sid(m,-1);
    auto dfs1=[&](auto&&self,int u)->void{
        sort(all(t[u]));
        int mx=-1;
        for(int v:t[u])self(self,v),siz[u]+=siz[v],chkmax(mx,siz[v])&&(son[u]=v),sm[u]+=sm[v];
        ll s=0;
        for(int i=0;i<t[u].size();i++)sid[t[u][i]]=i,s+=sm[t[u][i]],bs[t[u][i]]=s;
        if(b[u].tp>0){
            sm[u]+=(ll)t[u].size()*(t[u].size()-1)/2;
            s=0;
            for(int i=0;i<t[u].size();i++)ls[t[u][i]]=s,s+=sm[t[u][i]]+i;
            s=0;
            for(int i=(int)t[u].size()-1;~i;i--)rs[t[u][i]]=s,s+=sm[t[u][i]]+t[u].size()-i-1;
        }else if(!b[u].tp)sm[u]=1;
    };
    dfs1(dfs1,m-1);
    vi top(m,-1),dep(m,0);
    auto dfs2=[&](auto&&self,int u,int p)->void{
        top[u]=p;
        for(int v:t[u])ls[v]+=ls[u],rs[v]+=rs[u],dep[v]=dep[u]+1;
        if(~son[u])self(self,son[u],p);
        for(int v:t[u])if(v!=son[u])self(self,v,v);
    };
    dfs2(dfs2,m-1,m-1);
    // cerr<<"JZCAKNOIP\n";
    auto lca=[&](int x,int y){
        while(top[x]!=top[y])dep[top[x]]<dep[top[y]]?y=b[top[y]].fa:x=b[top[x]].fa;
        return dep[x]<dep[y]?x:y;
    };
    auto jump=[&](int x,int y){
        while(top[x]!=top[y]&&b[top[x]].fa!=y)x=b[top[x]].fa;
        if(top[x]==top[y])return son[y];
        else return top[x];
    };
    for(int i=0;i<q;i++){
        // cerr<<i<<'\n';
        int u=id[l[i]-1],v=id[r[i]+1],l=lca(u,v);
        // cerr<<u<<' '<<v<<' '<<l<<'\n';
        int x=jump(u,l),y=jump(v,l);
        // cerr<<x<<' '<<y<<'\n';
        int xx=sid[x],yy=sid[y];
        // cerr<<xx<<' '<<yy<<'\n';
        ll res=rs[u]-rs[x]+ls[v]-ls[y]+bs[t[l][yy-1]]-bs[x];
        if(b[l].tp!=-1)res+=(ll)(yy-xx-2)*(yy-xx-1)/2;
        ans[i]=res;
    }
    return ans;
}