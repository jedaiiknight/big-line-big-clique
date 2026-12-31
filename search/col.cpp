// Coloured search: k points, C colours; cost = #visible same-colour pairs + 4*(4-collinear excess). Zero cost => clique number <= C, no 4 collinear.
// usage: col R k C steps T0 T1 secs seed
#include <bits/stdc++.h>
using namespace std; typedef int16_t S; typedef uint32_t U; static const int M=32;
static uint64_t rs; static inline uint64_t rn(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs*0x2545F4914F6CDD1DULL;}
static inline int ri(int n){return (int)(((rn()>>32)*(uint64_t)n)>>32);} static inline double rd(){return (rn()>>11)*0x1p-53;}
struct P{alignas(64) S x[M],y[M];int c[M];int n;}; alignas(64) S al[M];
static inline void pr(const P&p,int i,int j,int&cnt,bool&blk){ S dx=p.x[j]-p.x[i],dy=p.y[j]-p.y[i],xi=p.x[i],yi=p.y[i],c=0,b=0;
  for(int r=0;r<M;r++){S ax=p.x[r]-xi,ay=p.y[r]-yi; S z=(S)(al[r]&(S)(-(S)((S)(dx*ay)==(S)(dy*ax)))); S t=(S)(ax*(S)(ax-dx)+ay*(S)(ay-dy)); c-=z; b|=(S)(z&(S)(-(S)(t<0)));} cnt=c;blk=b;}
static int eval(const P&p,int lim,int*bad,int&nb,int mv){ int cost=0;nb=0; int c;bool b;
  for(int j=0;j<p.n;j++)if(j!=mv&&mv>=0){ if(p.x[j]==p.x[mv]&&p.y[j]==p.y[mv])return 1<<20; pr(p,mv,j,c,b); if(c>3)return 1<<20;} // hard no-4-collinear
  for(int i=0;i<p.n;i++)for(int j=i+1;j<p.n;j++)if(p.c[i]==p.c[j]){pr(p,i,j,c,b); if(!b){bad[nb++]=i*M+j; if(++cost>lim)return cost;}}
  return cost;}
int main(int ac,char**v){int R=atoi(v[1]),k=atoi(v[2]),C=atoi(v[3]);long steps=atol(v[4]);double T0=atof(v[5]),T1=atof(v[6]),secs=atof(v[7]);rs=atoll(v[8])*0x9E3779B97F4A7C15ULL|1;for(int i=0;i<20;i++)rn();
  for(int r=0;r<M;r++)al[r]=r<k?-1:0; auto t0=chrono::steady_clock::now(); auto el=[&]{return chrono::duration<double>(chrono::steady_clock::now()-t0).count();};
  map<int,long> hist; long runs=0,ev=0; set<vector<pair<int,int>>> F;
  while(el()<secs){ P p; memset(&p,0,sizeof p); p.n=k; int bad[600],nb,b2[600],nb2;
    for(int i=0;i<k;i++){p.c[i]=i%C; for(;;){p.x[i]=ri(R);p.y[i]=ri(R);bool ok=true;for(int j=0;j<i&&ok;j++){ if(p.x[j]==p.x[i]&&p.y[j]==p.y[i])ok=false; int c=0; for(int r=0;r<=i&&ok;r++)c+=((p.x[j]-p.x[i])*(p.y[r]-p.y[i])==(p.y[j]-p.y[i])*(p.x[r]-p.x[i])); if(c>3)ok=false;} if(ok)break;}}
    int cur=eval(p,1<<20,bad,nb,-1),rb=cur; double T=T0,A=pow(T1/T0,1.0/steps);
    for(long s=0;s<steps&&cur;s++,T*=A){ P q=p; int i=ri(k),x,y; int m=ri(16); int mv=i;
      if(m==0){x=ri(R);y=ri(R);} else if(m<=2){x=p.x[i]+ri(3)-1;y=p.y[i]+ri(3)-1;}
      else if(m<=4){ int nc=ri(C); if(nc==p.c[i])continue; if(m==4){int j=ri(k); if(p.c[j]==p.c[i])continue; q.c[i]=p.c[j];q.c[j]=p.c[i];} else q.c[i]=nc; x=p.x[i];y=p.y[i];mv=-1;}
      else if(m<=8){ int e=bad[ri(nb)],a=e/M,b=e%M; if(i==a||i==b)continue; int dx=p.x[b]-p.x[a],dy=p.y[b]-p.y[a],g=__gcd(abs(dx),abs(dy)); if(g<2)continue; int l=(ri(2)&&g%2==0)?g/2:1+ri(g-1); x=p.x[a]+dx/g*l;y=p.y[a]+dy/g*l; }
      else if(m<=12){ int e=bad[ri(nb)],a=e/M,b=e%M; if(ri(2))swap(a,b); i=mv=b; int r=ri(k); if(r==a||r==b)continue; int dx=p.x[r]-p.x[a],dy=p.y[r]-p.y[a],g=__gcd(abs(dx),abs(dy)); int l=g+(ri(2)?g:1+ri(g+2)); x=p.x[a]+dx/g*l;y=p.y[a]+dy/g*l; }
      else { int a=ri(k),b=ri(k),e=ri(k),f=ri(k); if(a==b||e==f)continue; int ux=p.x[b]-p.x[a],uy=p.y[b]-p.y[a],wx=p.x[f]-p.x[e],wy=p.y[f]-p.y[e],D=ux*wy-uy*wx; if(!D)continue; int N=(p.x[e]-p.x[a])*wy-(p.y[e]-p.y[a])*wx; if((N*ux)%D||(N*uy)%D)continue; x=p.x[a]+N*ux/D;y=p.y[a]+N*uy/D;}
      if(x<0||y<0||x>=R||y>=R)continue; q.x[i]=x;q.y[i]=y; int lim=cur+(int)floor(-T*log(rd()+1e-300)); int e=eval(q,lim,b2,nb2,mv); ev++;
      if(e<=lim){cur=e;p=q;nb=nb2;memcpy(bad,b2,nb*sizeof(int));if(cur<rb)rb=cur;} }
    runs++;hist[rb]++;
    if(!cur){vector<pair<int,int>> z;for(int i=0;i<k;i++)z.push_back({p.x[i],p.y[i]});sort(z.begin(),z.end());int mx=z[0].first,my=1000;for(auto&a:z)my=min(my,a.second);for(auto&a:z){a.first-=mx;a.second-=my;}
      if(F.insert(z).second&&F.size()<=60){int cc[M]={0};for(int i=0;i<k;i++)cc[p.c[i]]++;sort(cc,cc+C,greater<int>());printf("FOUND %d C%d classes ",k,C);for(int i=0;i<C;i++)printf("%d%s",cc[i],i<C-1?"/":"");printf(" t=%.1f [",el());for(auto&a:z)printf("(%d,%d),",a.first,a.second);puts("]");fflush(stdout);}} }
  printf("END R%d k%d C%d runs %ld evals %.1fM distinct %zu hist:",R,k,C,runs,ev/1e6,F.size());for(auto&a:hist)printf(" %d:%ld",a.first,a.second);puts("");}
