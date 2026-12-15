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
    int n,m; ll k; cin>>n>>m>>k;
    vector<int> cb(m+2);
    rep(i,m){ int a; cin>>a; cb[a]++; }
    for(int v=m-1;v>=1;--v) cb[v]+=cb[v+1];
    vector<int> x(n); vector<ll> c(n);
    rep(i,n){ ll y,z; cin>>x[i]>>y>>z; k-=y; c[i]=z-y; }
    int N=1; while(N<m+1) N<<=1;
    vector<ll> mn(2*N,LLONG_MAX/4),lz(2*N,0);
    rng(v,1,m+1) mn[N+v]=cb[v];
    for(int i=N-1;i>=1;--i) mn[i]=min(mn[2*i],mn[2*i+1]);
    auto upd=[&](auto&& self,int o,int l,int r,int ql,int qr,ll d)->void{
        if(qr<l||r<ql) return;
        if(ql<=l&&r<=qr){ mn[o]+=d; lz[o]+=d; return; }
        int md=(l+r)/2;
        self(self,2*o,l,md,ql,qr,d); self(self,2*o+1,md+1,r,ql,qr,d);
        mn[o]=min(mn[2*o],mn[2*o+1])+lz[o];
    };
    auto qry=[&](auto&& self,int o,int l,int r,int ql,int qr)->ll{
        if(qr<l||r<ql) return LLONG_MAX/4;
        if(ql<=l&&r<=qr) return mn[o];
        int md=(l+r)/2;
        return min(self(self,2*o,l,md,ql,qr),self(self,2*o+1,md+1,r,ql,qr))+lz[o];
    };
    vector<int> id(n); iota(all(id),0);
    sort(all(id),[&](int i,int j){ return c[i]>c[j]; });
    int ans=0; vector<ll> rs;
    for(int i:id){
        if(qry(qry,1,0,N-1,1,x[i])>=1){ upd(upd,1,0,N-1,1,x[i],-1); ans++; }
        else rs.pb(c[i]);
    }
    sort(all(rs));
    for(ll v:rs){ if(v>k) break; k-=v; ans++; }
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
