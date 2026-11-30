#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <set>
#include <string>
#include <vector>
using namespace std;
using Mask=__uint128_t;
using I=int64_t;
struct P{I x,y,z; P operator-(P b)const{return {x-b.x,y-b.y,z-b.z};} P operator+(P b)const{return {x+b.x,y+b.y,z+b.z};} P operator*(I k)const{return {x*k,y*k,z*k};}};
I dot(P a,P b){return a.x*b.x+a.y*b.y+a.z*b.z;}
P cross(P a,P b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
Mask bit(int a){return Mask(1)<<a;}
int pop(Mask a){return __builtin_popcountll(uint64_t(a))+__builtin_popcountll(uint64_t(a>>64));}
int low(Mask a){return uint64_t(a)?__builtin_ctzll(uint64_t(a)):64+__builtin_ctzll(uint64_t(a>>64));}
int take(Mask &a){int x=low(a);a&=a-1;return x;}
int n,N,K; bool sym,stopfirst; vector<P> p; vector<I> q; vector<array<int,125>> maps; vector<Mask> cir,sph; vector<int> tri; vector<int> chosen; uint64_t nodes,solutions,weighted; bool first=true; Mask full;
int triple(int a,int b,int c){if(a>b)swap(a,b);if(b>c)swap(b,c);if(a>b)swap(a,b);return tri[(a*N+b)*N+c];}
Mask C(int a,int b,int c){return cir[triple(a,b,c)];}
const Mask *S(int a,int b,int c){return &sph[size_t(triple(a,b,c))*N];}
void setup(){
 for(int x=0;x<n;x++)for(int y=0;y<n;y++)for(int z=0;z<n;z++)p.push_back({x,y,z});N=p.size();full=bit(N)-1;
 for(P a:p)q.push_back(dot(a,a));
 array<int,3> perm={0,1,2};do{for(int f=0;f<8;f++){array<int,125> m{};for(int a=0;a<N;a++){I v[]={p[a].x,p[a].y,p[a].z};int b=0;for(int i=0;i<3;i++){int t=v[perm[i]];if(f>>i&1)t=n-1-t;b=b*n+t;}m[a]=b;}maps.push_back(m);}}while(next_permutation(perm.begin(),perm.end()));
 tri.resize(N*N*N,-1);int nt=0;for(int a=0;a<N;a++)for(int b=a+1;b<N;b++)for(int c=b+1;c<N;c++)tri[(a*N+b)*N+c]=nt++;
 cir.resize(nt);sph.resize(size_t(nt)*N);
 for(int a=0;a<N;a++)for(int b=a+1;b<N;b++)for(int c=b+1;c<N;c++){
  int t=triple(a,b,c);P u=p[b]-p[a],v=p[c]-p[a],w=cross(u,v);I ww=dot(w,w);if(!ww)continue;
  // In coordinates relative to a, circle equation ww*|r|^2 = h.r, in plane w.r=0.
  P h=cross(v,w)*dot(u,u)+cross(w,u)*dot(v,v);
  for(int d=0;d<N;d++){P r=p[d]-p[a];if(d!=a&&d!=b&&d!=c&&dot(w,r)==0&&ww*dot(r,r)==dot(h,r))cir[t]|=bit(d);}
  // Each noncoplanar quadruple is processed once; scatter its extension mask to all four triples.
  for(int d=c+1;d<N;d++){
   P r=p[d]-p[a];I det=dot(w,r);if(!det)continue;
   P H=cross(v,r)*dot(u,u)+cross(r,u)*dot(v,v)+w*dot(r,r);
   // det*|x|^2 = H.x in coordinates relative to a. Expand to global coordinates.
   I rhs=dot(H,p[a])+det*q[a]; // replaced below with expanded equation constant
   P G=H+p[a]*(2*det); rhs=dot(G,p[a])-det*q[a];
   Mask m=0;for(int e=0;e<N;e++)if(det*q[e]-dot(G,p[e])+rhs==0)m|=bit(e);
   m &= ~(bit(a)|bit(b)|bit(c)|bit(d));
   sph[size_t(t)*N+d]=m;sph[size_t(triple(a,b,d))*N+c]=m;sph[size_t(triple(a,c,d))*N+b]=m;sph[size_t(triple(b,c,d))*N+a]=m;
  }
 }
 cerr<<"SETUP n="<<n<<" triples="<<nt<<" bytes="<<sph.size()*sizeof(Mask)<<endl;
}
// Numeric comparison of reversed bit significance implements lexicographic set order.
bool canonical(Mask m){for(auto &g:maps){Mask z=0,t=m;while(t)z|=bit(g[take(t)]);Mask d=m^z;if(d && (z&bit(low(d))))return false;}return true;}
int orbit(Mask m){int stab=0;for(auto &g:maps){Mask z=0,t=m;while(t)z|=bit(g[take(t)]);stab+=z==m;}assert(48%stab==0);return 48/stab;}
bool nonplanar(){P a=p[chosen[0]];for(int j=1;j<(int)chosen.size();j++)for(int k=j+1;k<(int)chosen.size();k++){P w=cross(p[chosen[j]]-a,p[chosen[k]]-a);for(int l=k+1;l<(int)chosen.size();l++)if(dot(w,p[chosen[l]]-a))return true;}return false;}
void printset(ostream &o){for(int a:chosen)o<<" ("<<p[a].x<<","<<p[a].y<<","<<p[a].z<<")";}
// Greedy partition into independent classes of the compatibility graph.
int colorbound(Mask cand,const array<Mask,125>&adj,int limit){int k=0;while(cand){if(++k>=limit)return k;Mask avail=cand;while(avail){int a=take(avail);cand &= ~bit(a);avail &= ~adj[a];}}return k;}
bool dfs(Mask sel,Mask cand,const array<Mask,125>&adj){
 ++nodes;int depth=chosen.size(),need=K-depth;
 if(need==0){if(!nonplanar())return false;++solutions;weighted+=sym?orbit(sel):1;if(first||stopfirst){cout<<"WITNESS";printset(cout);cout<<endl;first=false;}return stopfirst;}
 if(pop(cand)<need)return false;
 if(need>=2&&colorbound(cand,adj,need)<need)return false;
 while(pop(cand)>=need){
  int v=take(cand);Mask nextsel=sel|bit(v);
  if(sym&&!canonical(nextsel))continue;
  Mask next=cand&adj[v];
  if(pop(next)<need-1)continue;
  // Existing graph already disallows a pair that with old selected points makes a forbidden set.
  // Adding v makes those pair conflicts into single conflicts, via adj[v].
  // New pair conflicts: circle through v, old point and two candidates; sphere through v, two old points and two candidates.
  array<Mask,125> newadj;
  if(need>=3){
   vector<const Mask*> sp;for(int i=0;i<depth;i++)for(int j=i+1;j<depth;j++)sp.push_back(S(chosen[i],chosen[j],v));
   Mask t=next;while(t){int a=take(t);Mask m=adj[a]&next;for(int b:chosen)m &= ~C(b,v,a);for(auto s:sp)m &= ~s[a];newadj[a]=m;}
  }else if(need==2){Mask t=next;while(t){int a=take(t);newadj[a]=0;}}
  chosen.push_back(v);if(dfs(nextsel,next,newadj))return true;chosen.pop_back();
 }
 return false;
}
int main(int argc,char**argv){if(argc<5){cerr<<"usage: search n target sym(0/1) mode(count/first) [first-part [last-part]]\n";return 2;}n=atoi(argv[1]);K=atoi(argv[2]);sym=atoi(argv[3]);stopfirst=string(argv[4])=="first";if(n<2||n>5||K<4||K>n*n*n)return 2;setup();int lo=argc>5?atoi(argv[5]):0,hi=argc>6?atoi(argv[6]):argc>5?lo:N-1;
 uint64_t total=0,wt=0;for(int a=lo;a<=hi;a++){if(a<0||a>=N)return 2;if(sym&&!canonical(bit(a)))continue;nodes=solutions=weighted=0;first=true;chosen={a};Mask cand=full&~(bit(a+1)-1);array<Mask,125> adj{};for(int b=a+1;b<N;b++)adj[b]=cand&~bit(b);auto start=chrono::steady_clock::now();bool found=dfs(bit(a),cand,adj);auto ms=chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now()-start).count();if(found){cout<<"PART "<<a<<" FOUND";printset(cout);cout<<endl;return 0;}cout<<"PART "<<a<<" EXHAUSTED nodes="<<nodes<<endl;cout<<"COUNTS part="<<a<<" solutions="<<solutions<<" weighted="<<weighted<<" ms="<<ms<<endl;total+=solutions;wt+=weighted;}
 cout<<"TOTAL solutions="<<total<<" weighted="<<wt<<endl;
}
