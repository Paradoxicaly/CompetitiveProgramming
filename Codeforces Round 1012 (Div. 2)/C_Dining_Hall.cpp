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
    int D=0;
    while((D+1)*(D+2)/2<2*n) D++;
    D+=3;
    vector<array<int,4>> c; vector<array<int,3>> tb;
    rng(a,0,D+1) rng(b,0,D+1-a){
        int id=sz(tb),x=3*a+1,y=3*b+1;
        tb.pb({x+y,x,y});
        c.pb({x+y,x,y,id}); c.pb({x+y+1,x,y+1,id}); c.pb({x+y+1,x+1,y,id}); c.pb({x+y+4,x+1,y+1,id});
    }
    sort(all(c));
    vector<int> o(sz(tb));
    rng(i,0,sz(tb)) o[i]=i;
    sort(all(o),[&](int i,int j){ return tb[i]<tb[j]; });
    vector<bool> u(sz(tb)); set<array<int,3>> f;
    int p=0,q=0;
    rng(i,0,n){
        int t; cin>>t;
        if(t){
            while(f.count({c[p][0],c[p][1],c[p][2]})) p++;
            f.insert({c[p][0],c[p][1],c[p][2]}); u[c[p][3]]=1; print(c[p][1],c[p][2]); p++;
        }else{
            while(u[o[q]]) q++;
            auto [d,x,y]=tb[o[q]]; u[o[q]]=1; f.insert({d,x,y}); print(x,y); q++;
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
