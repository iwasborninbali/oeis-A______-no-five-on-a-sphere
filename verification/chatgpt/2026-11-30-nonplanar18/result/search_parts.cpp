// Finer partition for long first-point parts. Same geometry and DFS as search.cpp.
#define main unsplit_main
#include "search.cpp"
#undef main

int main(int argc,char**argv){
 if(argc!=6){cerr<<"usage: search_parts n target first-id second-low second-high\n";return 2;}
 n=atoi(argv[1]);K=atoi(argv[2]);int a=atoi(argv[3]),lo=atoi(argv[4]),hi=atoi(argv[5]);
 sym=true;stopfirst=false;
 if(n<2||n>5||K<4||K>n*n*n||a<0||a>=n*n*n||lo<0||hi>=n*n*n||lo>hi)return 2;
 setup();
 if(!canonical(bit(a)))return 2;
 uint64_t total=0,wt=0;
 // Descending second IDs are processed first; each part is independent.
 for(int b=hi;b>=lo;b--){
  if(b<=a||!canonical(bit(a)|bit(b)))continue;
  nodes=solutions=weighted=0;first=true;chosen={a,b};
  Mask cand=full&~(bit(b+1)-1);array<Mask,125> adj{};
  // With two chosen points the only pair conflict is a concyclic four.
  for(int x=b+1;x<N;x++)adj[x]=cand&~bit(x)&~C(a,b,x);
  auto start=chrono::steady_clock::now();
  bool found=dfs(bit(a)|bit(b),cand,adj);assert(!found);
  auto ms=chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now()-start).count();
  cout<<"PART "<<a<<":"<<b<<" EXHAUSTED nodes="<<nodes<<endl;
  cout<<"COUNTS part="<<a<<":"<<b<<" solutions="<<solutions<<" weighted="<<weighted<<" ms="<<ms<<endl;
  total+=solutions;wt+=weighted;
 }
 cout<<"TOTAL solutions="<<total<<" weighted="<<wt<<endl;
}
