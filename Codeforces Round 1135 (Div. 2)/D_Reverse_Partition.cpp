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
    static vector<ll> F,I;
    if(F.empty()){
        int N=200005; F.assign(N,1); I.assign(N,1);
        rng(i,1,N) F[i]=F[i-1]*i%MOD;
        I[N-1]=pw(F[N-1],MOD-2);
        for(int i=N-1;i>0;--i) I[i-1]=I[i]*i%MOD;
    }
    int n,m,q; cin>>n>>m>>q;
    vector<ll> p(n+1);
    rng(i,1,n+1){ ll x; cin>>x; p[i]=p[i-1]+x; }
    vector<pair<ll,int>> d;
    rng(k,1,n) d.pb({p[k]+p[n-k]-p[n],k});
    sort(all(d));
    auto cnt=[&](ll x,int l,int r)->int{
        if(l>r) return 0;
        return lower_bound(all(d),make_pair(x,r+1))-lower_bound(all(d),make_pair(x,l));
    };
    int z=cnt(0,1,n-1),r=m-1;
    while(q--){
        int i; ll v; cin>>i>>v;
        int g=z;
        if(v){
            int a=i,b=n-i,c=n-i+1,e=i-1;
            g-=cnt(0,a,b)+cnt(0,c,e);
            g+=cnt(-v,a,b)+cnt(v,c,e);
        }
        print(g<r?0:F[g]*I[r]%MOD*I[g-r]%MOD);
    }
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
