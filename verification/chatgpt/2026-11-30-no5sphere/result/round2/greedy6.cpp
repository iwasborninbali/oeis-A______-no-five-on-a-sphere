// Deterministic seeded local greedy construction, strict or sphere-only nonplanar.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>
using namespace std;using I=int64_t;
struct P{I x,y,z;P operator-(P a)const{return{x-a.x,y-a.y,z-a.z};}P operator+(P a)const{return{x+a.x,y+a.y,z+a.z};}P operator*(I a)const{return{x*a,y*a,z*a};}};
I dot(P a,P b){return a.x*b.x+a.y*b.y+a.z*b.z;}P cross(P a,P b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}I sq(P a){return dot(a,a);}
using U=array<uint64_t,4>;U operator&(U a,U b){for(int i=0;i<4;i++)a[i]&=b[i];return a;}U operator~(U a){for(auto &x:a)x=~x;return a;}U& operator&=(U&a,U b){return a=a&b;}int pc(U a){int r=0;for(auto x:a)r+=__builtin_popcountll(x);return r;}void setbit(U&a,int i){a[i/64]|=1ull<<(i%64);}void clearbit(U&a,int i){a[i/64]&=~(1ull<<(i%64));}bool test(U a,int i){return (a[i/64]>>(i%64))&1;}
vector<P> p;int N,n;bool strict;U all{};vector<U> b3;vector<array<int,5>> C; // cache all triple masks, cache quadruples only on demand
struct Cache{uint32_t key=~0u;U mask{};};vector<Cache> cache(1<<20);int idx3(int a,int b,int c){if(a>b)swap(a,b);if(b>c)swap(b,c);if(a>b)swap(a,b);return C[a][1]+C[b][2]+C[c][3];}
U get4(int a,int b,int c,int d){if(a>b)swap(a,b);if(c>d)swap(c,d);if(a>c)swap(a,c);if(b>d)swap(b,d);if(b>c)swap(b,c);uint32_t key=C[a][1]+C[b][2]+C[c][3]+C[d][4];auto &e=cache[(key*2654435761u)>>(32-20)];if(e.key==key)return e.mask;P u=p[b]-p[a],v=p[c]-p[a],w=cross(u,v),t=p[d]-p[a];I det=dot(w,t);U q{};if(det){P H=cross(v,t)*sq(u)+cross(t,u)*sq(v)+w*sq(t);for(int j=0;j<N;j++){P r=p[j]-p[a];if(det*sq(r)==dot(H,r))setbit(q,j);}}else if(strict){if(test(b3[idx3(a,b,c)],d))q=all;else{P normal=sq(w)?w:cross(u,t);for(int j=0;j<N;j++)if(!dot(normal,p[j]-p[a]))setbit(q,j);}}e.key=key;return e.mask=q;}
U extend(const vector<int>&s,int v,U cand){clearbit(cand,v);for(int i=0;i<(int)s.size();i++)for(int j=i+1;j<(int)s.size();j++)cand&=~b3[idx3(s[i],s[j],v)];if(!pc(cand))return cand;for(int i=0;i<(int)s.size();i++)for(int j=i+1;j<(int)s.size();j++)for(int k=j+1;k<(int)s.size();k++){cand&=~get4(s[i],s[j],s[k],v);if(!pc(cand))return cand;}return cand;}
int main(int argc,char**argv){n=atoi(argv[1]);strict=atoi(argv[2]);int iterations=atoi(argv[3]),target=atoi(argv[4]);unsigned seed=atoi(argv[5]);mt19937 rng(seed);for(int x=0;x<n;x++)for(int y=0;y<n;y++)for(int z=0;z<n;z++)p.push_back({x,y,z});N=p.size();assert(N<=216);for(int i=0;i<N;i++)setbit(all,i);C.resize(N+1);for(int i=0;i<=N;i++){C[i][0]=1;for(int j=1;j<=4;j++)C[i][j]=(i?C[i-1][j]+C[i-1][j-1]:0);}b3.resize(C[N][3]);for(int a=0;a<N;a++)for(int b=a+1;b<N;b++)for(int c=b+1;c<N;c++){P u=p[b]-p[a],v=p[c]-p[a],w=cross(u,v);I g=sq(w),uu=sq(u),vv=sq(v),uv=dot(u,v);U m{};if(g){P h=u*(vv*(uu-uv))+v*(uu*(vv-uv));for(int j=0;j<N;j++){P t=p[j]-p[a];if(dot(w,t)==0&&g*sq(t)==dot(h,t))setbit(m,j);}}else if(strict)for(int j=0;j<N;j++)if(!sq(cross(u,p[j]-p[a])))setbit(m,j);clearbit(m,a);clearbit(m,b);clearbit(m,c);b3[idx3(a,b,c)]=m;}
vector<int> best,current;for(int iter=0;iter<iterations;iter++){vector<int>s;U cand=all;if(iter%50&&current.size()){auto t=current;shuffle(t.begin(),t.end(),rng);int remove=2+rng()%min(6,(int)t.size());t.resize(max(0,(int)t.size()-remove));for(int v:t){assert(test(cand,v));cand=extend(s,v,cand);s.push_back(v);}}
while(pc(cand)){vector<int> c;for(int i=0;i<N;i++)if(test(cand,i))c.push_back(i);shuffle(c.begin(),c.end(),rng);int samples=min((int)c.size(),1+(int)(rng()%4));int v=-1,score=-1;U next{};for(int j=0;j<samples;j++){auto q=extend(s,c[j],cand);int count=pc(q);if(count>score){v=c[j];next=q;score=count;}}s.push_back(v);cand=next;}
if(s.size()>best.size()){best=s;cout<<"BEST "<<best.size()<<" iter "<<iter;for(int v:best)cout<<" ("<<p[v].x<<","<<p[v].y<<","<<p[v].z<<")";cout<<endl;if((int)best.size()>=target)break;}if(s.size()>=current.size()||iter%50==0||rng()%20==0)current=s;}
cout<<"DONE best "<<best.size()<<endl;}
