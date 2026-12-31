// Exact: maximum size of a valid set in a w-column x h-row grid, by left-to-right column DFS.
// Valid = no 4 collinear, no 6 pairwise visible. Prefixes/suffixes of a valid set (cut by a line) are valid -> prune.
// usage: ex h wmax [target]  ; prints M(w,h) for w=1..wmax (Russian-doll bounds)
#include <bits/stdc++.h>
using namespace std; typedef uint32_t U; 
int h,W; int M_[40]; // M_[w] = max size in w consecutive columns
int px[40],py[40]; U adj[40]; long nodes; int goal; bool hit; int bx[40],by[40],bn; int curW;
static inline bool hasK5(U A){ // K5 inside A?
  for(U t=A;t;t&=t-1){U B=A&adj[__builtin_ctz(t)]&(t^(t&-t)); if(__builtin_popcount(B)<4)continue;
   for(U u=B;u;u&=u-1){U C=B&adj[__builtin_ctz(u)]&(u^(u&-u)); if(__builtin_popcount(C)<3)continue;
    for(U v=C;v;v&=v-1){U D=C&adj[__builtin_ctz(v)]&(v^(v&-v)); for(U w=D;w;w&=w-1) if(D&adj[__builtin_ctz(w)]&(w^(w&-w)))return true;}}}
  return false;}
static int G[64][64];
// points are added in lexicographic order; the new point is last, so it never blocks an earlier pair
bool addable(int n,int x,int y,U&vis){ // for each direction keep nearest; count per direction
  static thread_local int cnt; vis=0; int dxs[40],dys[40],near[40],c[40],m=0;
  for(int i=n-1;i>=0;i--){int dx=x-px[i],dy=y-py[i],g=G[dx][abs(dy)];dx/=g;dy/=g; int j=0;for(;j<m;j++)if(dxs[j]==dx&&dys[j]==dy)break; if(j==m){dxs[m]=dx;dys[m]=dy;c[m]=1;m++;vis|=1u<<i;} else if(++c[j]==3)return false;}
  return !hasK5(vis);}  // order n-1..0 is nearest first along any direction
void dfs(int n,int x,int y){ nodes++; if(n>=goal){hit=true;bn=n;copy(px,px+n,bx);copy(py,py+n,by);return;}
  // next point at (x', y') lexicographically after (x,y)
  int incol=0; for(int i=n-1;i>=0&&px[i]==x;i--)incol++;
  for(int X=x;X<curW;X++){ int rest=M_[curW-X-1]; int room=(X==x)?3-incol:3; if(n+min(room+rest,M_[curW-X])<goal) { if(X>x) return; }
    if(X==x&&room==0)continue;
    for(int Y=(X==x?y+1:0);Y<h;Y++){ int r2=min(room,h-Y); if(n+r2+rest<goal)break; U vis; if(!addable(n,X,Y,vis))continue;
      // interval bounds: points in columns a..X at most M_[X-a+1]; implied by validity
      px[n]=X;py[n]=Y;adj[n]=vis;U b=1u<<n;for(U t=vis;t;t&=t-1)adj[__builtin_ctz(t)]|=b;
      dfs(n+1,X,Y);
      for(U t=vis;t;t&=t-1)adj[__builtin_ctz(t)]&=~b; if(hit)return; } } }
int main(int c,char**v){h=atoi(v[1]);W=atoi(v[2]);for(int i=0;i<64;i++)for(int j=0;j<64;j++)G[i][j]=__gcd(i,j);
  M_[0]=0; for(curW=1;curW<=W;curW++){ auto t0=chrono::steady_clock::now(); M_[curW]=M_[curW-1]; nodes=0; M_[curW]=1000; // unknown for whole width
    int m=M_[curW-1]; for(;;){goal=m+1;hit=false;memset(adj,0,sizeof adj);dfs(0,0,-1);if(!hit)break;m=bn;} M_[curW]=m;
    printf("h=%d w=%d M=%d nodes=%ld t=%.1f [",h,curW,m,nodes,chrono::duration<double>(chrono::steady_clock::now()-t0).count()); for(int i=0;i<bn;i++)printf("(%d,%d),",bx[i],by[i]);puts("]");fflush(stdout);} }
