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
    ll a; int n; cin>>a>>n;
    vector<int> d(n); bool in[10]={};
    rep(i,n){ cin>>d[i]; in[d[i]]=1; }
    string s=to_string(a); int L=sz(s);
    int lo=d[0],hi=d[n-1],nz=-1;
    for(int v:d) if(v){ nz=v; break; }
    __int128 best=-1;
    auto add=[&](const string& t){
        if(t.empty()||(sz(t)>1&&t[0]=='0')) return;
        __int128 v=0; for(char ch:t) v=v*10+(ch-'0');
        __int128 df=v>a?v-a:a-v;
        if(best<0||df<best) best=df;
    };
    if(in[0]) add("0");
    if(nz>=0){
        if(L>1) add(string(L-1,char('0'+hi)));
        add(string(1,char('0'+nz))+string(L,char('0'+lo)));
    }
    rep(i,L){
        for(int v:d){
            int c=s[i]-'0';
            if(v<c) add(s.substr(0,i)+char('0'+v)+string(L-i-1,char('0'+hi)));
            if(v>c) add(s.substr(0,i)+char('0'+v)+string(L-i-1,char('0'+lo)));
        }
        if(!in[s[i]-'0']) break;
        if(i==L-1) add(s);
    }
    print((ll)best);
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
