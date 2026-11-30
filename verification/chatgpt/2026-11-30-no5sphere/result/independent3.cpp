// Independent full subset DP, integer row elimination on four linear equations.
#include <array>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
using I=int64_t;using U=uint32_t;
int rank_of(array<array<I,4>,4> a,int cols){int r=0;for(int j=0;j<cols && r<4;j++){int t=r;while(t<4&&!a[t][j])t++;if(t==4)continue;swap(a[r],a[t]);for(int i=r+1;i<4;i++){I x=a[r][j],y=a[i][j];for(int c=j;c<cols;c++)a[i][c]=x*a[i][c]-y*a[r][c];I g=0;for(int c=j;c<cols;c++)g=gcd(g,a[i][c]);if(g)for(int c=j;c<cols;c++)a[i][c]/=g;}r++;}return r;}
int main(){const U M=1u<<27;vector<uint8_t> good(M);array<array<I,3>,27> pts;for(int i=0;i<27;i++)pts[i]={i/9,(i/3)%3,i%3};uint64_t bad5=0;array<uint64_t,28> counts{};U example=0;int best=0;
for(U m=0;m<M;m++){int size=__builtin_popcount(m);if(size<5)good[m]=1;else if(size==5){array<int,5> ids;int j=0;for(U r=m;r;r&=r-1)ids[j++]=__builtin_ctz(r);array<array<I,4>,4> eq{};for(int i=0;i<4;i++)for(int c=0;c<3;c++){I x=pts[ids[i+1]][c],y=pts[ids[0]][c];eq[i][c]=x-y;eq[i][3]+=x*x-y*y;}good[m]=rank_of(eq,3)!=rank_of(eq,4);bad5+=!good[m];}else{good[m]=1;for(U r=m;r;r&=r-1){U b=r&-r;if(!good[m^b]){good[m]=0;break;}}}if(good[m]){counts[size]++;if(size>best){best=size;example=m;}}}
cout<<"all masks "<<M<<" forbidden five-sets "<<bad5<<"\n";for(int i=0;i<=27;i++)cout<<i<<" "<<counts[i]<<"\n";cout<<"maximum "<<best<<" witness";for(U r=example;r;r&=r-1){auto p=pts[__builtin_ctz(r)];cout<<" ("<<p[0]<<","<<p[1]<<","<<p[2]<<")";}cout<<"\n";}
