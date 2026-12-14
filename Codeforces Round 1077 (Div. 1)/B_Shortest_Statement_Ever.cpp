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
    ll x,y; cin>>x>>y;
    const int B=32;
    vector<array<ll,9>> f(B+1);
    f[0].fill(0);
    auto st=[](int c,int b,int v)->pair<int,ll>{
        if(c==0){ if(b==v) return {0,0}; return {b>v?1:2,1}; }
        return {c,c==1?b-v:v-b};
    };
    rng(b,0,B){
        rng(s,0,9){
            ll r=LLONG_MAX/4;
            rng(ch,0,3){
                int pb=ch==1,qb=ch==2;
                auto [cp,dp]=st(s/3,pb,x>>b&1);
                auto [cq,dq]=st(s%3,qb,y>>b&1);
                chmin(r,(dp+dq)*(1LL<<b)+f[b][cp*3+cq]);
            }
            f[b+1][s]=r;
        }
    }
    ll p=0,q=0; int s=0;
    for(int b=B-1;b>=0;--b){
        rng(ch,0,3){
            int pb=ch==1,qb=ch==2;
            auto [cp,dp]=st(s/3,pb,x>>b&1);
            auto [cq,dq]=st(s%3,qb,y>>b&1);
            if((dp+dq)*(1LL<<b)+f[b][cp*3+cq]==f[b+1][s]){ p|=(ll)pb<<b; q|=(ll)qb<<b; s=cp*3+cq; break; }
        }
    }
    print(p,q);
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
