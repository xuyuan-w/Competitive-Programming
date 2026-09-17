#include <bits/stdc++.h>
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

constexpr int inf = 1e9;

int N,M;
int n,m,q,k;
int inid[500050];
struct Query{
    int l,r,t,ans;
};
struct Modify{
    int l,r,p,q;
};
Modify a[500050];
Query b[500050];
int p[500050];
bool vis[500050];
vi c[1000010],d[1000010];

struct JZC:public vi{
    using vi::vi;
    void init(){sort(all(*this)),erase(unique(all(*this)),end());}
    int query(int x){return LB(all(*this),x)-begin();}
};

struct DS1{
    priority_queue<int>a,b;
    void insert(int x){a.push(-x);}
    void erase(int x){b.push(-x);}
    int getmin(){
        while(b.size()&&a.top()==b.top())a.pop(),b.pop();
        return a.size()?-a.top():inf;
    }
    void clear(){a.size()&&(a={},0),b.size()&&(b={},0);}
};

DS1 s[1000010];

struct DS2{
    int t[2100000];
    void pu(int x){t[x]=min(t[x*2],t[x*2+1]);}
    void build(int x,int l,int r){
        t[x]=inf;
        if(l==r)return;
        int mid=(l+r)>>1;
        build(x*2,l,mid),build(x*2+1,mid+1,r);
    }
    void modify(int x,int l,int r,const int&p,const int&v){
        if(l==r)return t[x]=v,void();
        int mid=(l+r)>>1;
        p<=mid?modify(x*2,l,mid,p,v):modify(x*2+1,mid+1,r,p,v),pu(x);
    }
    int bs(int x,int l,int r,const int&v){
        if(t[x]>v)return -1;
        if(l==r)return l;
        int mid=(l+r)>>1;
        if(t[x*2]>v)return bs(x*2+1,mid+1,r,v);
        else return bs(x*2,l,mid,v);
    }
    int query(int x,int l,int r,const int&p,const int&v){
        if(p>r||t[x]>v)return -1;
        if(l==r)return l;
        int mid=(l+r)>>1;
        if(p>mid)return query(x*2+1,mid+1,r,p,v);
        else if(int tmp=query(x*2,l,mid,p,v);tmp!=-1)return tmp;
        else return bs(x*2+1,mid+1,r,v);
    }
}t1;

struct DS3{
    int t[1100000];
    void pu(int x){t[x]=min(t[x*2],t[x*2+1]);}
    void pd(int x){chkmax(t[x*2],t[x]),chkmax(t[x*2+1],t[x]);}
    void build(int x,int l,int r){
        t[x]=inf;
        if(l==r)return;
        int mid=(l+r)>>1;
        build(x*2,l,mid),build(x*2+1,mid+1,r);
    }
    void modify(int x,int l,int r,int L,int R,int v){
        if(max(l,L)>min(r,R))return;
        if(L<=l&&r<=R)return chkmax(t[x],v),void();
        int mid=(l+r)>>1;
        pd(x),modify(x*2,l,mid,L,R,v),modify(x*2+1,mid+1,r,L,R,v),pu(x);
    }
    void modify(int x,int l,int r,int p,int v){
        if(l==r)return t[x]=v,void();
        int mid=(l+r)>>1;
        pd(x),(p<=mid)?modify(x*2,l,mid,p,v):modify(x*2+1,mid+1,r,p,v),pu(x);
    }
    template<typename F>
    void query(int x,int l,int r,int val,const F&f){
        if(t[x]>val)return;
        if(l==r)return t[x]=inf,f(l);
        int mid=(l+r)>>1;
        pd(x),query(x*2,l,mid,val,f),query(x*2+1,mid+1,r,val,f),pu(x);
    }
}t2;

vi op[1000010],oq[500050];
int SBJZC;

void cdx(int l,int r){
    int mid=(l+r-SBJZC)>>1;
    if(l==r&&SBJZC)return;
    static vi m1,qs;
    m1.clear(),qs.clear();
    for(int i=l;i<=mid;i++){
        while(c[i].size()&&a[c[i].back()].r>mid)m1.pb(c[i].back()),c[i].pop_back();
        for(int j:d[i])if(!vis[j]&&mid<=b[j].r&&b[j].r<=r)vis[j]=1,qs.eb(j);
    }
    if(qs.size()){
        static JZC jzc;
        jzc.clear();
        for(int i:qs)jzc.eb(b[i].t);
        jzc.init();
        for(int i=0;i<=jzc.size();i++)op[i].clear(),oq[i].clear();
        for(int i:m1)op[jzc.query(a[i].p)].pb(i),oq[jzc.query(a[i].q)].pb(i);
        t1.build(1,l,mid);
        for(int i=l;i<=mid;i++)s[i].clear();
        for(int i=0;i<jzc.size();i++){
            for(int j:op[i])s[a[j].l].insert(a[j].r),t1.modify(1,l,mid,a[j].l,s[a[j].l].getmin());
            for(int j:oq[i])s[a[j].l].erase(a[j].r),t1.modify(1,l,mid,a[j].l,s[a[j].l].getmin());
            int tmp=t1.query(1,l,mid,b[inid[jzc[i]]].l,b[inid[jzc[i]]].r);
            p[i]=tmp!=-1?tmp:mid+1;
        }
        const int V=jzc.size()-1;
        t2.build(1,0,V);
        for(int i=l;i<=mid;i++)op[i].clear();
        for(int i=0;i<jzc.size();i++)op[b[inid[jzc[i]]].l].pb(i);
        for(int i=l;i<=mid;i++){
            for(int j:op[i])t2.modify(1,0,V,j,i);
            for(int j:c[i]){
                int pp=jzc.query(a[j].p),qq=jzc.query(a[j].q)-1;
                if(pp<=qq)t2.modify(1,0,V,pp,qq,a[j].r+1);
            }
            t2.query(1,0,V,i,[&](int x){b[inid[jzc[x]]].ans&=(p[x]<=i);});
        }
    }
    if(l==r)return;
    cdx(l,mid),cdx(mid+1,r);
}

void solvel(){
    sort(a+1,a+m+1,[&](Modify x,Modify y){return x.r<y.r;});
    for(int i=1;i<=n;i++)c[i].clear(),d[i].clear();
    for(int i=1;i<=m;i++)c[a[i].l].pb(i);
    for(int i=1;i<=q;i++)vis[i]=!b[i].ans,d[b[i].l].pb(i);
    cdx(1,n);
}

void solve(int _Tid) {
    cin>>N>>M;
    for(int i=1;i<=M;i++){
        int op,x,y;
        cin>>op>>x;
        if(op==1)cin>>y,y--,m++,inid[i]=m,a[m]={x,y,i,inf};
        else if(op==2)a[inid[x]].q=i;
        else cin>>y,y--,q++,inid[i]=q,b[q]={x,y,i,1};
    }
    n=N;
    solvel();
    for(int i=1;i<=m;i++)swap(a[i].l,a[i].r),a[i].l=n-a[i].l+1,a[i].r=n-a[i].r+1;
    for(int i=1;i<=q;i++)swap(b[i].l,b[i].r),b[i].l=n-b[i].l+1,b[i].r=n-b[i].r+1;
    SBJZC=1;
    solvel();
    for(int i=1;i<=q;i++)cout<<(b[i].ans?"Y":"N")<<'\n';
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