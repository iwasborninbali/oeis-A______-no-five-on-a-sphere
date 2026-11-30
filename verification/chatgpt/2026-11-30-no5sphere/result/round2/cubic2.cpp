// Exact target search for C (sphere OR plane) and nonplanar A (sphere only).
// C at target>=5 permits no four affinely dependent lifted points.
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;using U=__uint128_t;using I=int64_t;
struct P{I x,y,z;P operator-(P a)const{return{x-a.x,y-a.y,z-a.z};}P operator+(P a)const{return{x+a.x,y+a.y,z+a.z};}P operator*(I a)const{return{x*a,y*a,z*a};}};
I dot(P a,P b){return a.x*b.x+a.y*b.y+a.z*b.z;}P cross(P a,P b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}I sq(P a){return dot(a,a);}
int pc(U m){return __builtin_popcountll(uint64_t(m))+__builtin_popcountll(uint64_t(m>>64));}int lo(U m){return uint64_t(m)?__builtin_ctzll(uint64_t(m)):64+__builtin_ctzll(uint64_t(m>>64));}U bit(int i){return U(1)<<i;}
int N,n,target;bool strict;vector<P> p;vector<int> roots;vector<U> b3,b4;int C[126][5],chosen[126];uint64_t nodes=0,prunes=0;vector<array<U,125>> sym;U all;using Graph=array<U,125>;vector<vector<U>> parts;
array<I,3> type(P a){array<I,3> q={abs(2*a.x-(n-1)),abs(2*a.y-(n-1)),abs(2*a.z-(n-1))};sort(q.begin(),q.end());return q;}
inline int idx3(int a,int b,int c){if(a>b)swap(a,b);if(b>c)swap(b,c);if(a>b)swap(a,b);return C[a][1]+C[b][2]+C[c][3];}
inline int idx4(int a,int b,int c,int d){if(a>b)swap(a,b);if(c>d)swap(c,d);if(a>c)swap(a,c);if(b>d)swap(b,d);if(b>c)swap(b,c);return C[a][1]+C[b][2]+C[c][3]+C[d][4];}
void generate(){for(int x=0;x<n;x++)for(int y=0;y<n;y++)for(int z=0;z<n;z++)p.push_back({x,y,z});N=p.size();all=bit(N)-1;stable_sort(p.begin(),p.end(),[](P a,P b){return type(a)>type(b);});for(int i=0;i<N;i++)if(i==0||type(p[i])!=type(p[i-1]))roots.push_back(i);
array<int,3> ax={0,1,2};do{for(int f=0;f<8;f++){array<U,125> images{};for(int i=0;i<N;i++){I a[3]={p[i].x,p[i].y,p[i].z},v[3];for(int j=0;j<3;j++)v[j]=(f>>j&1)?n-1-a[ax[j]]:a[ax[j]];int t=0;while(p[t].x!=v[0]||p[t].y!=v[1]||p[t].z!=v[2])t++;images[i]=bit(t);}sym.push_back(images);}}while(next_permutation(ax.begin(),ax.end()));for(int i=0;i<=N;i++){C[i][0]=1;for(int j=1;j<=4;j++)C[i][j]=(i?C[i-1][j]+C[i-1][j-1]:0);}b3.resize(C[N][3]);b4.resize(C[N][4]);uint64_t e3=0,e4=0;
for(int a=0;a<N;a++)for(int b=a+1;b<N;b++)for(int c=b+1;c<N;c++){
P u=p[b]-p[a],v=p[c]-p[a],w=cross(u,v);I g=sq(w),uu=sq(u),vv=sq(v),uv=dot(u,v);int idx=idx3(a,b,c);U m=0;
if(g){P h=u*(vv*(uu-uv))+v*(uu*(vv-uv));for(int j=0;j<N;j++){P t=p[j]-p[a];if(dot(w,t)==0&&g*sq(t)==dot(h,t))m|=bit(j);}}
else if(strict){for(int j=0;j<N;j++)if(!sq(cross(u,p[j]-p[a])))m|=bit(j);}
m&=~(bit(a)|bit(b)|bit(c));b3[idx]=m;e3+=pc(m);
for(int d=c+1;d<N;d++){P t=p[d]-p[a];I det=dot(w,t);U q=0;
if(det){P H=cross(v,t)*uu+cross(t,u)*vv+w*sq(t);for(int j=0;j<N;j++){P r=p[j]-p[a];if(det*sq(r)==dot(H,r))q|=bit(j);}}
else if(strict){if(m&bit(d))q=all;else{P normal=g?w:cross(u,t);assert(sq(normal));for(int j=0;j<N;j++)if(!dot(normal,p[j]-p[a]))q|=bit(j);}}
q&=~(bit(a)|bit(b)|bit(c)|bit(d));b4[idx+C[d][4]]=q;e4+=pc(q);}}
cout<<"GENERATED n "<<n<<" strict "<<strict<<" b3sum "<<e3<<" b4sum "<<e4<<" roots";for(int i:roots)cout<<" "<<i;cout<<endl;
// Sphere shell partitions, plus plane partitions for C; four is the capacity.
for(int x=0;x<=2*(n-1);x++)for(int y=0;y<=2*(n-1);y++)for(int z=0;z<=2*(n-1);z++){array<U,193> h{};for(int i=0;i<N;i++)h[sq(p[i]*2-P{x,y,z})]|=bit(i);vector<U> v;for(U m:h)if(m)v.push_back(m);parts.push_back(v);}
if(strict)for(int x=0;x<=2;x++)for(int y=-2;y<=2;y++)for(int z=-2;z<=2;z++){if(!x&&!y&&!z)continue;array<U,61> h{};for(int i=0;i<N;i++)h[30+dot(p[i],P{x,y,z})]|=bit(i);vector<U> v;for(U m:h)if(m)v.push_back(m);parts.push_back(v);}
auto bound=[](const vector<U>&v){int b=0;for(U m:v)b+=min(4,pc(m));return b;};stable_sort(parts.begin(),parts.end(),[&](auto&a,auto&b){return bound(a)<bound(b);});}
void print(U s){for(;s;s&=s-1){P v=p[lo(s)];cout<<" ("<<v.x<<","<<v.y<<","<<v.z<<")";}cout<<endl;}
bool canonical(int k,U s){for(auto &g:sym){U t=0;for(int i=0;i<k;i++)t|=g[chosen[i]];if(t!=s && (t&bit(lo(t^s))))return false;}return true;}
bool spatial(int k){P a=p[chosen[0]],u=p[chosen[1]]-a;for(int i=2;i<k;i++){P w=cross(u,p[chosen[i]]-a);if(sq(w))for(int j=i+1;j<k;j++)if(dot(w,p[chosen[j]]-a))return true;}return false;}
// Graph invariant: candidate pairs are compatible with all selected points.
// Add a vertex v: its neighbors are the feasible individual extensions;
// remove newly incompatible pairs using constraints involving v.
void extend(int k,int v,U cand,const Graph& g,Graph& h){int paira[300],pairb[300],np=0;for(int a=0;a<k;a++)for(int b=a+1;b<k;b++){paira[np]=chosen[a];pairb[np++]=chosen[b];}for(U t=cand;t;t&=t-1){int w=lo(t);U q=g[w]&cand;for(int a=0;a<k&&q;a++)q&=~b3[idx3(chosen[a],v,w)];for(int i=0;i<np&&q;i++)q&=~b4[idx4(paira[i],pairb[i],v,w)];h[w]=q;}}
// Greedy coloring with bitset independent classes; any extension is a clique.
int color(U cand,const Graph&g,int *order,int *colors){int nc=0,k=0;while(cand){nc++;U avail=cand;while(avail){int v=lo(avail);order[k]=v;colors[k++]=nc;cand^=bit(v);avail^=bit(v);avail&=~g[v];}}return k;}
bool dfs(int k,U s,U cand,const Graph&g){nodes++;int need=target-k;if(!need){if(strict||spatial(k)){cout<<"FOUND "<<target;print(s);return true;}return false;}if(pc(cand)<need)return false;
if(k<=3&&!canonical(k,s))return false;
if(k<=4||pc(cand)>=need+14){for(int i=0;i<min(16,(int)parts.size());i++){int b=0;for(U m:parts[i]){b+=min(pc(cand&m),4-pc(s&m));if(b>=need)break;}if(b<need)return false;}}
int order[125],colors[125],count=color(cand,g,order,colors);if(colors[count-1]<need){prunes++;return false;}
// First three points increasing, for lexicographic symmetry reduction.
if(k<3){while(pc(cand)>=need){int v=lo(cand);cand^=bit(v);U next=cand&g[v];if(pc(next)<need-1)continue;Graph h;extend(k,v,next,g,h);chosen[k]=v;if(dfs(k+1,s|bit(v),next,h))return true;if(k==1)cout<<"SECOND "<<chosen[0]<<" "<<v<<" nodes "<<nodes<<endl;}return false;}
for(int i=count-1;i>=0;i--){if(colors[i]<need){prunes++;break;}int v=order[i];cand^=bit(v);U next=cand&g[v];if(pc(next)<need-1)continue;Graph h;extend(k,v,next,g,h);chosen[k]=v;if(dfs(k+1,s|bit(v),next,h))return true;}return false;}
int main(int argc,char**argv){n=atoi(argv[1]);strict=atoi(argv[2]);target=atoi(argv[3]);assert(n>=2&&n<=5&&target>=5&&target<=23);generate();int from=argc>4?atoi(argv[4]):0,to=argc>5?atoi(argv[5]):roots.size();for(int j=from;j<to;j++){int r=roots[j];chosen[0]=r;uint64_t before=nodes;auto start=chrono::steady_clock::now();U cand=all&~(bit(r+1)-1);Graph g;for(U t=cand;t;t&=t-1){int v=lo(t);g[v]=cand^bit(v);}cout<<"START root "<<j<<" index "<<r<<endl;if(dfs(1,bit(r),cand,g)){cout<<"SAT root "<<j<<" nodes "<<nodes-before<<endl;return 0;}cout<<"UNSAT root "<<j<<" nodes "<<nodes-before<<" elapsed_ms "<<chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now()-start).count()<<endl;}cout<<"DONE n "<<n<<" strict "<<strict<<" target "<<target<<" roots "<<from<<".."<<to<<" nodes "<<nodes<<" color_prunes "<<prunes<<endl;}
