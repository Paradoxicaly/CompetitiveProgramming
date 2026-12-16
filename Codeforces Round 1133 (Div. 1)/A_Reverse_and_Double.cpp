/*
Tomato_Cultivator
*/
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int,int>;
using vi  = vector<int>;
#define pb push_back
#define fi first
#define se second
#define all(x) begin(x), end(x)
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0;i<(n);++i)
#define rng(i,a,b) for(int i=(a);i<(b);++i)
const int MOD = 1e9+7;
#ifdef Tomato
template<class T>
ostream& operator<<(ostream &o, const vector<T> &v){
   o<<"{"; for(int i=0;i<sz(v);i++) o<<(i?" ":"")<<v[i]; return o<<"}";
}
template<class A,class B>
ostream& operator<<(ostream &o,const pair<A,B>&p){ return o<<"("<<p.fi<<","<<p.se<<")"; }
template<class... A>
void bug__(int c,A... a){
   cerr<<"\e[1;"<<c<<"m"; ((cerr<<a<<' '),...); cerr<<"\e[0m\n";
}
#define bug_(c,x...) bug__(c,__LINE__,"[" + string(#x) + "]",x)
#define bug(x...) bug_(32,x)
#else
#define bug(x...) ((void)0)
#endif
template<class... T>
constexpr auto min(T... a){ return std::min({a...}); }
template<class... T>
constexpr auto max(T... a){ return std::max({a...}); }
template<class... T> void input(T&... a){ (cin>>...>>a); }
template<class T,class... Ts>
void print(const T& a,const Ts&... b){
   cout<<a; (cout<<...<<(cout<<' ',b)); cout<<'\n';
}
void print(){ cout<<'\n'; }
template<class T> bool chmin(T& a,const T& b){ if(b<a){a=b; return true;} return false; }
template<class T> bool chmax(T& a,const T& b){ if(a<b){a=b; return true;} return false; }
ll gcdll(ll a,ll b){ return b?gcdll(b,a%b):a; }
ll pw(ll a,ll b,ll m=MOD){
   ll r=1%m; a%=m;
   while(b>0){ if(b&1) r=r*a%m; a=a*a%m; b>>=1; }
   return r;
}
void solve(){
    int n; cin>>n;
    vector<ll> a(n+2);
    rng(i,1,n+1) cin>>a[i];
    int m=n-1;
    vector<ll> g(n+1,0),pr(n+2,0),sf(n+2,0);
    rng(i,1,m+1) g[i]=abs(a[i]-a[i+1]);
    rng(i,1,m+1) pr[i]=max(pr[i-1],g[i]);
    for(int i=m;i>=1;--i) sf[i]=max(sf[i+1],g[i]);
    int K=1; while((1<<K)<=m) K++;
    vector<vector<ll>> sp(K,vector<ll>(m+2,0));
    rng(i,1,m+1) sp[0][i]=g[i];
    rng(k,1,K) for(int i=1;i+(1<<k)-1<=m;++i) sp[k][i]=max(sp[k-1][i],sp[k-1][i+(1<<(k-1))]);
    auto qm=[&](int l,int r)->ll{
        if(l>r) return 0;
        int k=31-__builtin_clz(r-l+1);
        return max(sp[k][l],sp[k][r-(1<<k)+1]);
    };
    ll G=pr[m],ans=G;
    auto ev=[&](int l,int r){
        ll c=2*qm(l,r-1);
        if(l>=3) chmax(c,pr[l-2]);
        if(r+1<=m) chmax(c,sf[r+1]);
        if(l>1) chmax(c,abs(a[l-1]-2*a[r]));
        if(r<n) chmax(c,abs(2*a[l]-a[r+1]));
        chmin(ans,c);
    };
    vector<int> M;
    rng(i,1,m+1) if(g[i]==G) M.pb(i);
    if(sz(M)<=2) for(int p:M){
        rng(r,p+1,n+1) ev(p+1,r);
        rng(l,1,p+1) ev(l,p);
    }
    print(ans);
}
int main(){
   ios::sync_with_stdio(false);
   cin.tie(nullptr);
   int T=1;
   if(cin>>T){
       while(T--) solve();
   }
   return 0;
}
