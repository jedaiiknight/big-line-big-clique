// SA at fixed size with affine symmetry. usage: sa W H k sym steps T0 T1 seconds seed
// sym: 0 none, 1 point reflection (180), 2 order 3 (lattice), 3 order 4, 4 reflection x, 5 swap x<->y, 6 order 6
#include <bits/stdc++.h>
using namespace std; typedef int16_t S; typedef uint32_t U;
static const int M=32; static uint64_t rs; static inline uint64_t rn(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs*0x2545F4914F6CDD1DULL;}
static inline int ri(int n){return (int)(((rn()>>32)*(uint64_t)n)>>32);} static inline double rd(){return (rn()>>11)*0x1p-53;}
struct P{alignas(64) S x[M],y[M]; int n;};
static int WCOL=6;
static int eval(const P&p,int lim){ // returns cost, may stop once >lim
  int n=p.n; U adj[M]={0}; int col=0;
  for(int i=0;i<n;i++){ alignas(64) S ax[M],ay[M]; for(int r=0;r<M;r++){ax[r]=p.x[r]-p.x[i];ay[r]=p.y[r]-p.y[i];}
    for(int j=i+1;j<n;j++){ S dx=ax[j],dy=ay[j]; if(!dx&&!dy) return 1<<20; S c=0,b=0;
      for(int r=0;r<M;r++){ S z=(S)(-(S)((S)(dx*ay[r])==(S)(dy*ax[r]))); S t=(S)(ax[r]*(S)(ax[r]-dx)+ay[r]*(S)(ay[r]-dy)); c-=z; b|=(S)(z&(S)(-(S)(t<0))); }
      if(c>3) col+=c-3; if(!b){adj[i]|=1u<<j;} } }
  int cost=col*WCOL; if(cost>lim) return cost;
  for(int a=0;a<n;a++){U A=adj[a]; if(__builtin_popcount(A)<5)continue; for(U t=A;t;t&=t-1){int b=__builtin_ctz(t);U B=A&adj[b]; if(__builtin_popcount(B)<4)continue;
   for(U u=B;u;u&=u-1){int c=__builtin_ctz(u);U C=B&adj[c]; if(__builtin_popcount(C)<3)continue; for(U v=C;v;v&=v-1){int d=__builtin_ctz(v);U D=C&adj[d];
     for(U w=D;w;w&=w-1){int e=__builtin_ctz(w); cost+=__builtin_popcount(D&adj[e]);}} if(cost>lim)return cost;}}}
  return cost;}
int W,H,k,sym;
static int orb(int x,int y,int*ox,int*oy){ // coordinates centred
  auto add=[&](int n,int a,int b){for(int i=0;i<n;i++)if(ox[i]==a&&oy[i]==b)return n;ox[n]=a;oy[n]=b;return n+1;}; int n=0; n=add(n,x,y);
  if(sym==1)n=add(n,-x,-y); else if(sym==2){n=add(n,-y,x-y);n=add(n,y-x,-x);} else if(sym==3){n=add(n,-y,x);n=add(n,-x,-y);n=add(n,y,-x);} else if(sym==4)n=add(n,-x,y); else if(sym==5)n=add(n,y,x);
  else if(sym==6){int a=x,b=y;for(int i=0;i<5;i++){int na=a-b,nb=a;a=na;b=nb;n=add(n,a,b);}} return n;}
int main(int c,char**v){W=atoi(v[1]);H=atoi(v[2]);k=atoi(v[3]);sym=atoi(v[4]);long steps=atol(v[5]);double T0=atof(v[6]),T1=atof(v[7]),secs=atof(v[8]);rs=atoll(v[9])*0x9E3779B97F4A7C15ULL|1;for(int i=0;i<20;i++)rn();
  // symmetric modes: coords x in [-W..W] step per parity (W = radius, H = parity offset: 0 centre on lattice, 1 half-lattice i.e. odd coords)
  auto t0=chrono::steady_clock::now(); auto el=[&]{return chrono::duration<double>(chrono::steady_clock::now()-t0).count();};
  auto rp=[&](int&x,int&y){ if(!sym){x=ri(W);y=ri(H);} else if(H==0){x=ri(2*W+1)-W;y=ri(2*W+1)-W;} else {x=2*ri(2*W)-2*W+1;y=2*ri(2*W)-2*W+1; if(H==2)y--; }};
  auto in=[&](int x,int y){ if(!sym)return x>=0&&y>=0&&x<W&&y<H; int R=H?2*W:W; return abs(x)<=R&&abs(y)<=R;};
  map<int,int> hist; int best=1<<20; long runs=0,ev=0; set<vector<pair<int,int>>> found; int st=H?2:1;
  while(el()<secs){ // state as orbit reps
    vector<array<int,2>> reps; auto build=[&](const vector<array<int,2>>&R,P&p){p.n=0;int ox[8],oy[8];for(auto&r:R){int m=sym?orb(r[0],r[1],ox,oy):(ox[0]=r[0],oy[0]=r[1],1); if(p.n+m>M-1)return false; for(int i=0;i<m;i++){p.x[p.n]=ox[i];p.y[p.n]=oy[i];p.n++;}} for(int i=p.n;i<M;i++){p.x[i]=101+0*i;p.y[i]=0;} 
        // padding far away & never collinear between: handled by using copies of point 0 at t>=0
        for(int i=p.n;i<M;i++){p.x[i]=0;p.y[i]=0;} return true;};
    // padding trick: pad with a point that is counted? avoid by setting pad = huge parity-free coords
    auto pad=[&](P&p){for(int i=p.n;i<M;i++){p.x[i]=127;p.y[i]=113;}};
    P p,q; do{reps.clear();int n=0;while(n<k){int x,y;rp(x,y);int ox[8],oy[8];int m=sym?orb(x,y,ox,oy):1;if(n+m>k)continue;reps.push_back({x,y});n+=m;}build(reps,p);pad(p);}while(eval(p,1<<19)>=(1<<20));
    int cur=eval(p,1<<28),rb=cur; double T=T0,al=pow(T1/T0,1.0/steps);
    for(long s=0;s<steps&&cur;s++,T*=al){ int i=ri(reps.size()); auto o=reps[i]; int x,y; int m=ri(4);
      if(m==0){rp(x,y);} else if(m==1){x=o[0]+st*(ri(3)-1);y=o[1]+st*(ri(3)-1);} else { int a=ri(p.n),b=ri(p.n); if(a==b)continue; int dx=p.x[b]-p.x[a],dy=p.y[b]-p.y[a]; int g=__gcd(abs(dx),abs(dy))/ (H&&sym?1:1); dx/=g;dy/=g; int l=ri(2*g+3)-g/2-1; x=p.x[a]+dx*l;y=p.y[a]+dy*l; if(sym&&H&&((x&1)==0|| ((y&1)==0)!=(H==2)))continue;}
      if(!in(x,y)||(x==o[0]&&y==o[1]))continue; auto R=reps;R[i]={x,y}; if(!build(R,q)||q.n!=k)continue; bool ok=true; if(sym)for(int a=0;a<q.n&&ok;a++)ok=in(q.x[a],q.y[a]); if(!ok)continue; pad(q);
      int lim=cur+(int)floor(-T*log(rd()+1e-300)); int e=eval(q,lim); ev++; if(e<=lim){cur=e;p=q;reps.swap(R);if(cur<rb)rb=cur;} }
    runs++;hist[rb]++; if(rb<best){best=rb;}
    if(cur==0){vector<pair<int,int>> z;for(int i=0;i<p.n;i++)z.push_back({p.x[i],p.y[i]});sort(z.begin(),z.end());int mx=z[0].first,my=1000;for(auto&a:z)my=min(my,a.second);for(auto&a:z){a.first-=mx;a.second-=my;} if(found.insert(z).second&&found.size()<=40){printf("FOUND %d t=%.1f [",k,el());for(auto&a:z)printf("(%d,%d),",a.first,a.second);puts("]");fflush(stdout);}}
  }
  printf("W%d H%d k%d sym%d runs %ld evals %.2fM distinct %zu best %d hist:",W,H,k,sym,runs,ev/1e6,found.size(),best);int z=0;for(auto&a:hist){if(z++>7)break;printf(" %d:%d",a.first,a.second);}puts("");}
