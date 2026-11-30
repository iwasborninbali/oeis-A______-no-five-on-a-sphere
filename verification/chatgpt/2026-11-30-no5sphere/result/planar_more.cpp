// General planar enumeration for cubic grid n=3..7; doubled centered offset.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <set>
#include <vector>
using namespace std; using I=int64_t;using U=uint64_t;
struct P{I x,y,z;P operator-(P a)const{return{x-a.x,y-a.y,z-a.z};}P operator+(P a)const{return{x+a.x,y+a.y,z+a.z};}P operator*(I a)const{return{x*a,y*a,z*a};}};
I dot(P a,P b){return a.x*b.x+a.y*b.y+a.z*b.z;}P cross(P a,P b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}I sq(P a){return dot(a,a);}
int pc(U m){return __builtin_popcountll(m);}int lo(U m){return __builtin_ctzll(m);} U bit(int i){return U(1)<<i;}
vector<P> grid,pts;vector<U> circles;int best=0;uint64_t nodes=0;vector<P> witness;
void dfs(U s,U cand){nodes++;int k=pc(s);if(k>best){best=k;witness.clear();for(U t=s;t;t&=t-1)witness.push_back(pts[lo(t)]);cout<<"best "<<best;for(P p:witness)cout<<" ("<<p.x<<","<<p.y<<","<<p.z<<")";cout<<"\n";}
while(k+pc(cand)>best){int i=lo(cand);cand&=cand-1;U next=cand;for(U m:circles)if((m&bit(i))&&pc(m&s)==3)next&=~m;dfs(s|bit(i),next);}}
int main(int argc,char**argv){int n=atoi(argv[1]);assert(n>=3&&n<=7);int N=n*n*n;for(int x=0;x<n;x++)for(int y=0;y<n;y++)for(int z=0;z<n;z++)grid.push_back({x,y,z});set<array<I,4>> planes;for(int a=0;a<N;a++)for(int b=a+1;b<N;b++)for(int c=b+1;c<N;c++){P w=cross(grid[b]-grid[a],grid[c]-grid[a]);I g=gcd(gcd(w.x,w.y),w.z);if(!g)continue;w={w.x/g,w.y/g,w.z/g};I d=dot(w,grid[a]*2-P{n-1,n-1,n-1});array<I,3> q={abs(w.x),abs(w.y),abs(w.z)};sort(q.begin(),q.end());planes.insert({q[0],q[1],q[2],abs(d)});}
vector<pair<int,array<I,4>>> work;for(auto q:planes){int count=0;for(P p:grid)count+=dot(P{q[0],q[1],q[2]},p*2-P{n-1,n-1,n-1})==q[3];work.push_back({count,q});}sort(work.rbegin(),work.rend());cout<<"plane types "<<work.size()<<"\n";for(auto [count,q]:work){if(count<=best)break;pts.clear();for(P p:grid)if(dot(P{q[0],q[1],q[2]},p*2-P{n-1,n-1,n-1})==q[3])pts.push_back(p);assert(pts.size()<=size_t(n*n));set<U> cs;for(int a=0;a<count;a++)for(int b=a+1;b<count;b++)for(int c=b+1;c<count;c++){P u=pts[b]-pts[a],v=pts[c]-pts[a];I g=sq(cross(u,v));if(!g)continue;I uu=sq(u),vv=sq(v),uv=dot(u,v);P h=u*(vv*(uu-uv))+v*(uu*(vv-uv));U m=0;for(int i=0;i<count;i++){P t=pts[i]-pts[a];if(g*sq(t)==dot(h,t))m|=bit(i);}if(pc(m)>=5)cs.insert(m);}circles.assign(cs.begin(),cs.end());cout<<"plane "<<q[0]<<","<<q[1]<<","<<q[2]<<","<<q[3]<<" points "<<count<<" circles "<<circles.size()<<"\n";dfs(0,bit(count)-1);}cout<<"DONE planar max "<<best<<" nodes "<<nodes<<"\n";}
