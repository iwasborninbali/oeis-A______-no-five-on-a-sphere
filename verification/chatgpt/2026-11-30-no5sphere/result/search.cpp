#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <set>
#include <vector>
using namespace std;
using U=uint64_t; using I=int64_t;
struct P { I x,y,z; P operator-(P b)const{return{x-b.x,y-b.y,z-b.z};} P operator+(P b)const{return{x+b.x,y+b.y,z+b.z};} P operator*(I a)const{return{x*a,y*a,z*a};} };
I dot(P a,P b){return a.x*b.x+a.y*b.y+a.z*b.z;}
P cross(P a,P b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
I norm(P a){return dot(a,a);}
int pc(U m){return __builtin_popcountll(m);} int low(U m){return __builtin_ctzll(m);} U bit(int i){return U(1)<<i;}
int N,n,dim,k; vector<P> p; vector<U> constraints, bans, shells; int C[65][6]; vector<int> chosen; U bestmask=0; int best=0,target=0; uint64_t nodes=0, solutions=0; set<U> orbits; vector<vector<int>> sym;
void init_sym(){array<int,3> a={0,1,2}; do {if(dim==2 && a[2]!=2)continue;for(int f=0;f<(1<<dim);++f){vector<int> s;for(P v:p){I x[3]={v.x,v.y,v.z};I y[3];for(int j=0;j<3;j++)y[j]=(f>>j&1)?n-1-x[a[j]]:x[a[j]];s.push_back(dim==3?(y[0]*n+y[1])*n+y[2]:y[0]*n+y[1]);}sym.push_back(s);}}while(next_permutation(a.begin(),a.end()));}
U canonical(U m){U b=m;for(auto &s:sym){U t=0;for(U r=m;r;r&=r-1)t|=bit(s[low(r)]);b=min(b,t);}return b;}
void generate(){set<U> cs;for(int a=0;a<N;a++)for(int b=a+1;b<N;b++)for(int c=b+1;c<N;c++){
 P u=p[b]-p[a],v=p[c]-p[a],w=cross(u,v); I g=norm(w);if(!g)continue;
 // Circle center relative to a is h/d, in span(u,v); d=2*Gram determinant.
 I uu=norm(u),vv=norm(v),uv=dot(u,v);P h=u*(vv*(uu-uv))+v*(uu*(vv-uv)); I d=2*g; U m=0;
 for(int j=0;j<N;j++){P t=p[j]-p[a];if(dot(t,w)==0 && d*norm(t)==2*dot(h,t))m|=bit(j);}
 if(pc(m)>k)cs.insert(m);
 if(dim==3)for(int e=c+1;e<N;e++){
 P t=p[e]-p[a];I det=dot(w,t);if(!det)continue;
 // Unique sphere center relative to a is H/(2 det), by reciprocal basis.
 P H=cross(v,t)*uu+cross(t,u)*vv+w*norm(t);U q=0;
 for(int j=0;j<N;j++){P r=p[j]-p[a];if(det*norm(r)==dot(H,r))q|=bit(j);}
 if(pc(q)>k)cs.insert(q);
 }
 }
 constraints.assign(cs.begin(),cs.end()); sort(constraints.begin(),constraints.end(),[](U a,U b){return pc(a)>pc(b)||(pc(a)==pc(b)&&a<b);});
 cerr<<"constraints "<<constraints.size()<<" maxsize "<<(constraints.empty()?0:pc(constraints[0]))<<"\n";
}
void add_bans(U rem,U selected,int left,int idx,U all){if(!left){bans[idx]|=all&~selected;return;}while(pc(rem)>=left){int a=low(rem);rem&=rem-1;add_bans(rem,selected|bit(a),left-1,idx+C[a][k-left+1],all);}}
void build(){for(int i=0;i<=N;i++){C[i][0]=1;for(int j=1;j<=5;j++)C[i][j]=(i?C[i-1][j]+C[i-1][j-1]:0);}bans.resize(C[N][k]);for(U m:constraints)add_bans(m,0,k,0,m);}
void printmask(U m){for(;m;m&=m-1){P v=p[low(m)];cout<<" ("<<v.x<<","<<v.y;if(dim==3)cout<<","<<v.z;cout<<")";}cout<<"\n";}
// Several partitions into concentric shells, used as exact upper bounds.
vector<vector<U>> partitions;
void makeparts(){for(int x=0;x<=2*(n-1);x++)for(int y=0;y<=2*(n-1);y++)for(int z=0;z<=(dim==3?2*(n-1):0);z++){
 vector<U> h(12*n*n+1);for(int i=0;i<N;i++){P a=p[i]*2-P{ x,y,z};h[norm(a)]|=bit(i);}vector<U> v;int bound=0;for(U m:h)if(m){v.push_back(m);bound+=min(k,pc(m));} if(bound<N-2)partitions.push_back(v);
 }sort(partitions.begin(),partitions.end(),[](auto&a,auto&b){auto f=[](auto&v){int r=0;for(U m:v)r+=min(k,pc(m));return r;};return f(a)<f(b);});cerr<<"partitions "<<partitions.size()<<"\n";}
int upper(U selected,U cand,int need){int b=pc(cand);for(auto& part:partitions){int t=0;for(U m:part){t+=min(pc(cand&m),k-pc(selected&m));if(t>=need)break;}if(t<need)return t;}return b;}
void dfs(U selected,U cand){++nodes;int s=chosen.size();if(s>best){best=s;bestmask=selected;cout<<"best "<<best<<" nodes "<<nodes;printmask(selected);cout.flush();}
 if(target&&s==target){solutions++;orbits.insert(canonical(selected));return;}
 int goal=target?target:best+1;if(s+pc(cand)<goal)return;
 // Partition bound can be expensive; use only near the root or with many candidates.
 if(s<=3 && s+upper(selected,cand,goal-s)<goal)return;
 while(cand){goal=target?target:best+1;if(s+pc(cand)<goal)break;int a=low(cand);cand&=cand-1;U next=cand;
 if(k==3){for(int i=0;i<s;i++)for(int j=i+1;j<s;j++)next&=~bans[C[chosen[i]][1]+C[chosen[j]][2]+C[a][3]];}
 else {for(int i=0;i<s;i++)for(int j=i+1;j<s;j++)for(int l=j+1;l<s;l++)next&=~bans[C[chosen[i]][1]+C[chosen[j]][2]+C[chosen[l]][3]+C[a][4]];}
 chosen.push_back(a);dfs(selected|bit(a),next);chosen.pop_back();
 }}
int main(int argc,char**argv){dim=atoi(argv[1]);n=atoi(argv[2]);k=dim+1; if(argc>3)target=atoi(argv[3]);for(int x=0;x<n;x++)for(int y=0;y<n;y++)for(int z=0;z<(dim==3?n:1);z++)p.push_back({x,y,z});N=p.size();assert(N<=64);init_sym();generate();build();makeparts();dfs(0,N==64?~U(0):bit(N)-1);cout<<"DONE dim "<<dim<<" n "<<n<<" best "<<best<<" target "<<target<<" nodes "<<nodes<<" solutions "<<solutions<<" orbits "<<orbits.size()<<"\n";printmask(bestmask);}
