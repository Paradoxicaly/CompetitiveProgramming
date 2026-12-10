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
    vector<int> a(n);
    for(auto&x:a) cin>>x;
    int ans=0;
    vector<int> c(n+2),lo(2*n+2),hi(2*n+2);
    rng(L,1,n/2+1){
        fill(all(c),0); fill(all(lo),INT_MAX); fill(all(hi),-1);
        deque<int> qx,qn; int d=0;
        rng(i,0,n){
            if(++c[a[i]]==2) d++;
            while(sz(qx)&&a[qx.back()]<=a[i]) qx.pop_back();
            while(sz(qn)&&a[qn.back()]>=a[i]) qn.pop_back();
            qx.pb(i); qn.pb(i);
            if(i>=L){ if(--c[a[i-L]]==1) d--; }
            while(qx.front()<=i-L) qx.pop_front();
            while(qn.front()<=i-L) qn.pop_front();
            if(i>=L-1&&!d&&a[qx.front()]-a[qn.front()]==L-1){
                int m=a[qn.front()],s=i-L+1;
                chmin(lo[m],s); chmax(hi[m],s);
            }
        }
        rng(m,1,n+1) if(m+L<=n&&hi[m]>=0&&hi[m+L]>=0&&(hi[m+L]>=lo[m]+L||hi[m]>=lo[m+L]+L)){ ans=L; break; }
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
