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
    int n,q; cin>>n>>q;
    int N=1; while(N<n) N<<=1;
    vector<int> t(2*N,INT_MAX);
    rep(i,n) cin>>t[N+i];
    for(int i=N-1;i>=1;--i) t[i]=min(t[2*i],t[2*i+1]);
    auto qm=[&](int l,int r){
        int s=INT_MAX;
        for(l+=N,r+=N+1;l<r;l>>=1,r>>=1){
            if(l&1) chmin(s,t[l++]);
            if(r&1) chmin(s,t[--r]);
        }
        return s;
    };
    while(q--){
        int o,x,y; cin>>o>>x>>y;
        if(o==1){
            int i=N+x-1; t[i]=y;
            for(i>>=1;i;i>>=1) t[i]=min(t[2*i],t[2*i+1]);
        }else{
            int l=x-1,lo=0,hi=y-x;
            if(qm(l,l+hi)>hi){ print(0); continue; }
            while(lo<hi){ int md=(lo+hi)/2; if(qm(l,l+md)<=md) hi=md; else lo=md+1; }
            print(qm(l,l+lo)==lo?1:0);
        }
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
