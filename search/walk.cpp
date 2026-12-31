// Exact walk on valid sets using ALL intersection points of lines through pairs (rational, no grid).
// stdin: lines with [(x,y),...]; usage: walk LIM secs seed   ; tries S+q (prints BIG) and S-p+q (new states)
#include <bits/stdc++.h>
using namespace std; typedef long long ll; typedef uint32_t U; typedef vector<pair<ll,ll>> Set;
static bool k6(const U*adj,U all){ for(U z=all;z;z&=z-1){int a=__builtin_ctz(z);U A=adj[a]&all&(z&(z-1)); if(__builtin_popcount(A)<5)continue;
  for(U t=A;t;t&=t-1){U B=A&adj[__builtin_ctz(t)]&(t&(t-1)); if(__builtin_popcount(B)<4)continue; for(U u=B;u;u&=u-1){U C=B&adj[__builtin_ctz(u)]&(u&(u-1)); if(__builtin_popcount(C)<3)continue;
   for(U v=C;v;v&=v-1){U D=C&adj[__builtin_ctz(v)]&(v&(v-1)); for(U w=D;w;w&=w-1) if(D&adj[__builtin_ctz(w)]&(w&(w-1)))return true;}}}} return false;}
static Set norm(Set z){sort(z.begin(),z.end());ll mx=z[0].first,my=z[0].second;for(auto&a:z)my=min(my,a.second);ll g=0;for(auto&a:z){a.first-=mx;a.second-=my;g=__gcd(g,__gcd(a.first,a.second));}for(auto&a:z){a.first/=g;a.second/=g;}return z;}
static ll ext(const Set&s){ll m=0;for(auto&a:s)m=max({m,a.first,a.second});return m;}
static void out(const char*t,const Set&s){printf("%s %zu [",t,s.size());for(auto&a:s)printf("(%lld,%lld),",a.first,a.second);puts("]");fflush(stdout);}
int main(int c,char**v){ll LIM=atoll(v[1]);double secs=atof(v[2]);mt19937_64 R(atoi(v[3])); map<size_t,vector<Set>> Q; map<size_t,set<Set>> seen; size_t top=0; string l;
  while(getline(cin,l)){size_t p=l.find('[');if(p==string::npos)continue;vector<ll> n;ll cur=0;bool in=false,neg=false;for(size_t i=p;i<l.size();i++){if(isdigit(l[i])){cur=cur*10+l[i]-'0';in=true;}else{if(in)n.push_back(neg?-cur:cur);neg=l[i]=='-';cur=0;in=false;}}Set s;for(size_t i=0;i+1<n.size();i+=2)s.push_back({n[i],n[i+1]});s=norm(s);if(seen[s.size()].insert(s).second)Q[s.size()].push_back(s);top=max(top,s.size());}
  auto t0=chrono::steady_clock::now(); auto el=[&]{return chrono::duration<double>(chrono::steady_clock::now()-t0).count();}; long st=0;
  while(el()<secs){ size_t lev=top; while(lev&&Q[lev].empty())lev--; if(!lev)break; if(lev==top&&(R()&3)==0&&!Q[top-1].empty())lev=top-1; auto&q=Q[lev]; 
    // pick smaller-extent of 3 random states
    size_t bi=R()%q.size(); for(int t=0;t<2;t++){size_t j=R()%q.size(); if(ext(q[j])<ext(q[bi]))bi=j;} Set S=q[bi]; q[bi]=q.back();q.pop_back(); st++;
    int n=S.size(); U all=(1u<<n)-1; struct L{ll A,B,C;int i,j;}; vector<L> P; vector<vector<U>> blk(n,vector<U>(n,0)); map<array<ll,3>,int> ln;
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){ll A=S[j].second-S[i].second,B=S[i].first-S[j].first,C=A*S[i].first+B*S[i].second; P.push_back({A,B,C,i,j}); for(int r=0;r<n;r++)if(r!=i&&r!=j&&A*S[r].first+B*S[r].second==C){ auto a=S[i],b=S[j],x=S[r]; if((a<x)&&(x<b))blk[i][j]|=1u<<r;} blk[j][i]=blk[i][j]; ll g=__gcd(__gcd(A,B),C);if(A<0||(A==0&&B<0))g=-llabs(g);else g=llabs(g);ln[{A/g,B/g,C/g}];}
    vector<array<ll,3>> LL;for(auto&a:ln)LL.push_back(a.first); set<array<ll,3>> cand;
    for(size_t a=0;a<LL.size();a++)for(size_t b=a+1;b<LL.size();b++){auto&x=LL[a];auto&y=LL[b];ll D=x[0]*y[1]-y[0]*x[1];if(!D)continue;ll X=x[2]*y[1]-y[2]*x[1],Y=x[0]*y[2]-y[0]*x[2];if(D<0){D=-D;X=-X;Y=-Y;}ll g=__gcd(D,__gcd(llabs(X),llabs(Y)));cand.insert({D/g,X/g,Y/g});}
    for(auto&z:cand){ll D=z[0],X=z[1],Y=z[2]; if(D>LIM)continue; bool dup=false; int self=-1; for(int i=0;i<n;i++)if(S[i].first*D==X&&S[i].second*D==Y)dup=true; if(dup)continue;
      U hid[32]={0}; U nb[32]={0}; // hid[i]: points between q and i ; nb pairs blocked by q
      for(auto&p:P)if(p.A*X+p.B*Y==p.C*D){ auto cmp=[&](int i){ll a=S[i].first*D-X; if(a)return a>0?1:-1; ll b=S[i].second*D-Y; return b>0?1:-1;}; int si=cmp(p.i),sj=cmp(p.j); if(si!=sj){nb[p.i]|=1u<<p.j;nb[p.j]|=1u<<p.i;} else { // same side: nearer hides farther. order S[i]<S[j]
            if(si>0)hid[p.j]|=1u<<p.i; else hid[p.i]|=1u<<p.j; } }
      // pairs collinear with q grouped: line with q having >=3 S points
      U lm[32]={0}; for(auto&p:P)if(p.A*X+p.B*Y==p.C*D){lm[p.i]|=1u<<p.j;lm[p.j]|=1u<<p.i;}
      vector<U> big; U ok=all; bool bad4=false; for(int i=0;i<n;i++){int k=__builtin_popcount(lm[i]); if(k>=3){ok=0;break;} if(k==2)ok&=lm[i]|(1u<<i);} bool any=false; for(int i=0;i<n;i++)if(__builtin_popcount(lm[i])==2)any=true;
      for(int p=any?0:-1;p<n;p++){ if(p>=0&&!(ok>>p&1))continue; U rem=p<0?0:1u<<p; U use=(all&~rem)|(1u<<n); U adj[32];memset(adj,0,sizeof adj);
        for(int i=0;i<n;i++)if(use>>i&1){ for(int j=i+1;j<n;j++)if((use>>j&1)&&!(blk[i][j]&~rem)&&!(nb[i]>>j&1)){adj[i]|=1u<<j;adj[j]|=1u<<i;} if(!(hid[i]&~rem)){adj[i]|=1u<<n;adj[n]|=1u<<i;} }
        if(k6(adj,use)){continue;}
        Set T; for(int i=0;i<n;i++)if(i!=p)T.push_back({S[i].first*D,S[i].second*D}); T.push_back({X,Y}); T=norm(T); if(ext(T)>LIM&&p>=0)continue;
        if(seen[T.size()].insert(T).second){ if(T.size()>top){top=T.size();out("BIG",T);} else if(T.size()==top&&seen[top].size()<=20)out("SAME",T); if(ext(T)<=LIM)Q[T.size()].push_back(T);} } }
    if(st%200==0){printf("# states %ld t=%.0f:",st,el());for(auto&a:seen)printf(" %zu:%zu(open %zu)",a.first,a.second.size(),Q[a.first].size());puts("");fflush(stdout);} }
  printf("END states %ld:",st);for(auto&a:seen)printf(" %zu:%zu(open %zu)",a.first,a.second.size(),Q[a.first].size());puts("");}
