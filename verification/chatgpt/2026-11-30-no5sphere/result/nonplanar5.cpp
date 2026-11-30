// Search the stronger hereditary conditions necessary for every nonplanar admissible set.
// A completed root proves no set of target size in its symmetry-reduced branch.
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <fstream>
#include <vector>
using namespace std;using U=__uint128_t;using I=int64_t;
struct P{I x,y,z;P operator-(P a)const{return{x-a.x,y-a.y,z-a.z};}P operator+(P a)const{return{x+a.x,y+a.y,z+a.z};}P operator*(I a)const{return{x*a,y*a,z*a};}};
I dot(P a,P b){return a.x*b.x+a.y*b.y+a.z*b.z;}P cross(P a,P b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}I sq(P a){return dot(a,a);}
int pc(U m){return __builtin_popcountll(uint64_t(m))+__builtin_popcountll(uint64_t(m>>64));}int lo(U m){return uint64_t(m)?__builtin_ctzll(uint64_t(m)):64+__builtin_ctzll(uint64_t(m>>64));}U bit(int i){return U(1)<<i;}
constexpr int N=125;vector<P> p;vector<int> roots;vector<U> b3,b4;int C[126][5],chosen[126],target;uint64_t nodes=0,prunes=0;vector<vector<U>> parts;vector<array<U,N>> sym;array<U,10> orbit{};vector<array<int,10>> patterns;int second_limit=N;U all=bit(N)-1;
array<I,3> type(P a){array<I,3> q={abs(a.x-2),abs(a.y-2),abs(a.z-2)};sort(q.begin(),q.end());return q;}
void generate(){for(int x=0;x<5;x++)for(int y=0;y<5;y++)for(int z=0;z<5;z++)p.push_back({x,y,z});stable_sort(p.begin(),p.end(),[](P a,P b){return type(a)>type(b);});for(int i=0;i<N;i++)if(i==0||type(p[i])!=type(p[i-1]))roots.push_back(i);
for(int j=0;j<10;j++)for(int i=roots[j];i<(j==9?N:roots[j+1]);i++)orbit[9-j]|=bit(i);
array<int,3> ax={0,1,2};do{for(int f=0;f<8;f++){array<U,N> images;for(int i=0;i<N;i++){I a[3]={p[i].x,p[i].y,p[i].z},v[3];for(int j=0;j<3;j++)v[j]=(f>>j&1)?4-a[ax[j]]:a[ax[j]];int t=0;while(p[t].x!=v[0]||p[t].y!=v[1]||p[t].z!=v[2])t++;images[i]=bit(t);}sym.push_back(images);}}while(next_permutation(ax.begin(),ax.end()));for(int i=0;i<=N;i++){C[i][0]=1;for(int j=1;j<=4;j++)C[i][j]=(i?C[i-1][j]+C[i-1][j-1]:0);}b3.resize(C[N][3]);b4.resize(C[N][4]);uint64_t e3=0,e4=0;
for(int a=0;a<N;a++)for(int b=a+1;b<N;b++)for(int c=b+1;c<N;c++){
P u=p[b]-p[a],v=p[c]-p[a],w=cross(u,v);I g=sq(w);if(!g)continue;I uu=sq(u),vv=sq(v),uv=dot(u,v);P h=u*(vv*(uu-uv))+v*(uu*(vv-uv));int idx=C[a][1]+C[b][2]+C[c][3];U m=0;for(int j=c+1;j<N;j++){P t=p[j]-p[a];if(dot(w,t)==0&&g*sq(t)==dot(h,t))m|=bit(j);}b3[idx]=m;e3+=pc(m);
for(int d=c+1;d<N;d++){P t=p[d]-p[a];I det=dot(w,t);if(!det)continue;P H=cross(v,t)*uu+cross(t,u)*vv+w*sq(t);U q=0;for(int j=d+1;j<N;j++){P r=p[j]-p[a];if(det*sq(r)==dot(H,r))q|=bit(j);}b4[idx+C[d][4]]=q;e4+=pc(q);}}
cout<<"forbidden circles "<<e3<<" noncoplanar-first-four sphere five-sets "<<e4<<" roots";for(int i:roots)cout<<" "<<i;cout<<endl;
for(int x=0;x<=8;x++)for(int y=0;y<=8;y++)for(int z=0;z<=8;z++){array<U,193> h{};for(int i=0;i<N;i++)h[sq(p[i]*2-P{x,y,z})]|=bit(i);vector<U> v;for(U m:h)if(m)v.push_back(m);parts.push_back(v);}auto bound=[](const vector<U>&v){int b=0;for(U m:v)b+=min(4,pc(m));return b;};stable_sort(parts.begin(),parts.end(),[&](auto&a,auto&b){return bound(a)<bound(b);});cout<<"best global shell bound "<<bound(parts[0])<<endl;
}
void print(U s){for(;s;s&=s-1){P v=p[lo(s)];cout<<" ("<<v.x<<","<<v.y<<","<<v.z<<")";}cout<<endl;}
bool dfs(int k,U s,U cand){nodes++;if(k<=4){for(auto &g:sym){U t=0;for(int i=0;i<k;i++)t|=g[chosen[i]];if(t!=s && (t&bit(lo(t^s))))return false;}}int need=target-k;if(!patterns.empty()){int used[10],avail[10],maxcap[10]={};for(int j=0;j<10;j++){used[j]=pc(s&orbit[j]);avail[j]=used[j]+pc(cand&orbit[j]);}bool ok=false;for(auto &pat:patterns){bool fits=true;for(int j=0;j<10;j++)if(pat[j]<used[j]||pat[j]>avail[j]){fits=false;break;}if(fits){ok=true;for(int j=0;j<10;j++)maxcap[j]=max(maxcap[j],pat[j]);}}if(!ok)return false;for(int j=0;j<10;j++)if(maxcap[j]==used[j])cand&=~orbit[j];}if(need==0){cout<<"FOUND "<<target;print(s);return true;}if(pc(cand)<need)return false;
// Exact bound from disjoint sphere shells; cheap subset of centres only.
if(k<=5||pc(cand)>=need+12){for(int i=0;i<16;i++){int b=0;for(U m:parts[i]){b+=min(pc(cand&m),4-pc(s&m));if(b>=need)break;}if(b<need)return false;}}
// Precompute two-candidate compatibility, given the chosen prefix.
U next[N];int pairidx[253],tripleidx[1771];int np=0,nt=0;for(int a=0;a<k;a++)for(int b=a+1;b<k;b++){int v=C[chosen[a]][1]+C[chosen[b]][2];pairidx[np++]=v;for(int c=b+1;c<k;c++)tripleidx[nt++]=v+C[chosen[c]][3];}
for(U t=cand;t;){int v=lo(t);t&=t-1;U q=t;for(int i=0;i<np&&q;i++)q&=~b3[pairidx[i]+C[v][3]];for(int i=0;i<nt&&q;i++)q&=~b4[tripleidx[i]+C[v][4]];next[v]=q;}
// Greedy coloring of compatibility graph: each color is pairwise incompatible.
if(k>=3){int colors=0;U todo=cand;while(todo&&colors<need){colors++;U avail=todo;while(avail){int v=lo(avail);todo^=bit(v);avail^=bit(v);avail&=~next[v];}}if(colors<need){prunes++;return false;}}
while(pc(cand)>=need){int v=lo(cand);if(k==1&&v>=second_limit)break;cand&=cand-1;chosen[k]=v;if(dfs(k+1,s|bit(v),next[v]))return true;if(k==1)cout<<"SECOND "<<chosen[0]<<" "<<v<<" nodes "<<nodes<<endl;}return false;}
int main(int argc,char**argv){target=argc>1?atoi(argv[1]):18;assert(target>=1&&target<=23);generate();int from=argc>2?atoi(argv[2]):0,to=argc>3?atoi(argv[3]):roots.size();int second_start=0;if(argc>4){assert(to==from+1&&argc>=6);second_start=atoi(argv[4]);second_limit=atoi(argv[5]);assert(second_start>=0&&second_start<second_limit&&second_limit<=N);}if(argc>6){ifstream f(argv[6]);assert(f);array<int,10> a;while(f>>a[0]){for(int j=1;j<10;j++)assert(f>>a[j]);assert(accumulate(a.begin(),a.end(),0)==target);patterns.push_back(a);}assert(!patterns.empty());cout<<"patterns "<<patterns.size()<<endl;}for(int j=from;j<to;j++){int r=roots[j];chosen[0]=r;auto start=chrono::steady_clock::now();uint64_t before=nodes;cout<<"START root "<<j<<" index "<<r<<endl;if(argc>4)cout<<"second range "<<second_start<<".."<<second_limit<<endl;if(dfs(1,bit(r),all&~(bit(max(r+1,second_start))-1))){cout<<"SAT root "<<j<<endl;return 0;}cout<<"UNSAT root "<<j<<" nodes "<<nodes-before<<" elapsed_ms "<<chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now()-start).count()<<endl;}cout<<"DONE target "<<target<<" roots "<<from<<".."<<to<<" nodes "<<nodes<<" color_prunes "<<prunes<<endl;}
