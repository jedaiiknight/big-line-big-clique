// 5-fold symmetric sets with coordinates in Z[zeta5]: t orbits of 5, optional centre. cost = #K6 + 6*(4-line excess)
// usage: pent t centre B steps T0 T1 secs seed
#include <bits/stdc++.h>
using namespace std; typedef uint32_t U; typedef array<int,4> E; typedef complex<double> Cx; mt19937_64 g; 
static E rot(E a){return {-a[3],a[0]-a[3],a[1]-a[3],a[2]-a[3]};} static Cx z5[4]; static Cx emb(E a){Cx s=0;for(int i=0;i<4;i++)s+=double(a[i])*z5[i];return s;}
static int eval(const vector<Cx>&p,int lim){int n=p.size();U adj[32]={0};int col=0;for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){Cx d=p[j]-p[i];if(norm(d)<1e-9)return 1<<20;int c=0;bool b=false;for(int r=0;r<n;r++){Cx a=p[r]-p[i];if(fabs(d.real()*a.imag()-d.imag()*a.real())<1e-7){c++;Cx e=p[r]-p[j];if(a.real()*e.real()+a.imag()*e.imag()<-1e-7)b=true;}}if(c>3)col+=c-3;if(!b){adj[i]|=1u<<j;}}
  int cost=6*col;if(cost>lim)return cost;for(int a=0;a<n;a++){U A=adj[a];for(U t=A;t;t&=t-1){U B=A&adj[__builtin_ctz(t)];if(__builtin_popcount(B)<4)continue;for(U u=B;u;u&=u-1){U C=B&adj[__builtin_ctz(u)];if(__builtin_popcount(C)<3)continue;for(U v=C;v;v&=v-1){U D=C&adj[__builtin_ctz(v)];for(U w=D;w;w&=w-1)cost+=__builtin_popcount(D&adj[__builtin_ctz(w)]);}if(cost>lim)return cost;}}}return cost;}
int main(int c,char**v){int t=atoi(v[1]),ce=atoi(v[2]),B=atoi(v[3]);long steps=atol(v[4]);double T0=atof(v[5]),T1=atof(v[6]),secs=atof(v[7]);g.seed(atoi(v[8]));for(int i=0;i<4;i++)z5[i]=polar(1.0,2*M_PI*i/5);
  auto ri=[&](int n){return (int)(g()%n);};auto rd=[&]{return (g()>>11)*0x1p-53;};auto bl=[&](const vector<E>&r){vector<Cx>p;if(ce)p.push_back(0);for(E a:r)for(int i=0;i<5;i++){p.push_back(emb(a));a=rot(a);}return p;};
  auto t0=chrono::steady_clock::now();auto el=[&]{return chrono::duration<double>(chrono::steady_clock::now()-t0).count();};map<int,long>h;long runs=0;int shown=0;
  while(el()<secs){vector<E>r(t);auto rp=[&]{E a;for(int&x:a)x=ri(2*B+1)-B;return a;};do for(auto&a:r)a=rp();while(eval(bl(r),1<<19)>=(1<<20));int cur=eval(bl(r),1<<28),rb=cur;double T=T0,A=pow(T1/T0,1.0/steps);
    for(long s=0;s<steps&&cur;s++,T*=A){auto q=r;int i=ri(t);if(ri(3)==0)q[i]=rp();else{q[i][ri(4)]+=ri(2)?1:-1;if(ri(3)==0)q[i][ri(4)]+=ri(2)?1:-1;}bool ok=true;for(int x:q[i])if(abs(x)>B)ok=false;if(!ok)continue;int lim=cur+(int)floor(-T*log(rd()+1e-300));int e=eval(bl(q),lim);if(e<=lim){cur=e;r=q;rb=min(rb,cur);}}
    runs++;h[rb]++;if(!cur&&shown++<5){printf("FOUND %d:",5*t+ce);for(auto&a:r)printf(" (%d,%d,%d,%d)",a[0],a[1],a[2],a[3]);puts("");fflush(stdout);}}
  printf("END t%d c%d B%d runs %ld hist:",t,ce,B,runs);int k=0;for(auto&a:h){if(k++>5)break;printf(" %d:%ld",a.first,a.second);}puts("");}
