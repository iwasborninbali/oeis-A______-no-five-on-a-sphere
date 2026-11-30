// Continuation: fixed sorted canonical prefixes, with additional safe pruning.
#define main unsplit_main
#include "search.cpp"
#undef main
#include <sstream>
Mask images[126][48], imagebit[48][125], inverseprefix[48][126];
int inversemap[48][125];
void prepare_maps(){
 for(int g=0;g<48;g++){
  for(int v=0;v<N;v++){imagebit[g][v]=bit(maps[g][v]);inversemap[g][maps[g][v]]=v;}
  for(int j=0;j<N;j++)inverseprefix[g][j+1]=inverseprefix[g][j]|bit(inversemap[g][j]);
 }
}
// Check canonicality by cached images, exactly the original test.
bool extend_images(int depth, Mask sel, int v){
 Mask s=sel|bit(v);
 for(int g=0;g<48;g++){
  Mask t=images[depth][g]|imagebit[g][v];images[depth+1][g]=t;
  Mask d=s^t;if(d && (t&bit(low(d))))return false;
 }
 return true;
}
// Remove v if adding its transformed image makes the prefix irreparably
// noncanonical at a position <= last. All future original IDs exceed last.
Mask canonical_candidates(int depth, Mask sel, Mask cand, int last){
 for(int g=0;g<48 && cand;g++){
  Mask t=images[depth][g],d=sel^t;
  int j=d?low(d):last+1;
  // Earlier entries equal: a new image there cannot be in t (v outside sel).
  cand &= ~inverseprefix[g][j];
  // Filling the first missing original point may expose a later extra image.
  if(d){Mask rest=d&(d-1);if(rest){int k=low(rest);if(k<=last && (t&bit(k)))cand &= ~bit(inversemap[g][j]);}}
 }
 return cand;
}
// Peel vertices with too few neighbors to be in a clique of size need.
Mask core(Mask cand,const array<Mask,125>&adj,int need){
 if(need<=1)return cand;
 bool change;do{change=false;Mask t=cand;while(t){int a=take(t);if(pop(adj[a]&cand)<need-1){cand &= ~bit(a);change=true;}}}while(change && pop(cand)>=need);
 return cand;
}
// Exact (or conservatively abandoned) clique decision on the pair graph.
// Colors of an ordered prefix upper-bound its clique number. The budget
// can only return "possibly exists", never an unjustified rejection.
bool clique_possible(Mask cand,const array<Mask,125>&adj,int need,int &budget){
 if(need<=1)return need==0||cand!=0;
 if(pop(cand)<need)return false;
 if(--budget<0)return true;
 int order[125],colors[125],m=0,c=0;Mask rest=cand;
 while(rest){
  ++c;Mask avail=rest;
  while(avail){int v=take(avail);rest&=~bit(v);avail&=~adj[v];order[m]=v;colors[m++]=c;}
 }
 for(int j=m-1;j>=0;j--){
  if(colors[j]<need)return false;
  int v=order[j];cand&=~bit(v);
  if(clique_possible(cand&adj[v],adj,need-1,budget))return true;
 }
 return false;
}
bool dfs_fast(Mask sel,Mask cand,const array<Mask,125>&adj){
 ++nodes;int depth=chosen.size(),need=K-depth;
 if(need==0){if(!nonplanar())return false;++solutions;weighted+=sym?orbit(sel):1;if(first||stopfirst){cout<<"WITNESS";printset(cout);cout<<endl;first=false;}return stopfirst;}
 if(pop(cand)<need)return false;
 if(sym)cand=canonical_candidates(depth,sel,cand,chosen.back());
 if(pop(cand)<need)return false;
 cand=core(cand,adj,need);
 if(pop(cand)<need)return false;
 if(need>=2){int budget=128;if(!clique_possible(cand,adj,need,budget))return false;}
 while(pop(cand)>=need){
  int v=take(cand);Mask next=cand&adj[v];
  if(pop(next)<need-1)continue;
  if(sym&&!extend_images(depth,sel,v))continue;
  Mask nextsel=sel|bit(v);
  array<Mask,125> newadj;
  if(need>=3){
   vector<const Mask*> sp;for(int i=0;i<depth;i++)for(int j=i+1;j<depth;j++)sp.push_back(S(chosen[i],chosen[j],v));
   Mask t=next;while(t){int a=take(t);Mask m=adj[a]&next;for(int b:chosen)m &= ~C(b,v,a);for(auto s:sp)m &= ~s[a];newadj[a]=m;}
  }else if(need==2){Mask t=next;while(t){int a=take(t);newadj[a]=0;}}
  chosen.push_back(v);if(dfs_fast(nextsel,next,newadj))return true;chosen.pop_back();
 }
 return false;
}
// Initialize any prefix by replaying the original graph updates, without
// optional bounds; impossible prefixes can still be reported exhausted.
bool start_prefix(const vector<int>&prefix,Mask &sel,Mask &cand,array<Mask,125>&adj){
 sel=0;cand=full;chosen.clear();for(int a=0;a<N;a++)adj[a]=full&~bit(a);
 for(int v:prefix){
  if(!(cand&bit(v)))return false;
  if(sym&&!extend_images(chosen.size(),sel,v))return false;
  cand &= adj[v]&~(bit(v+1)-1);
  array<Mask,125> nextadj{};
  Mask t=cand;while(t){int a=take(t);Mask m=adj[a]&cand;for(int b:chosen)m &= ~C(b,v,a);for(int i=0;i<(int)chosen.size();i++)for(int j=i+1;j<(int)chosen.size();j++)m &= ~S(chosen[i],chosen[j],v)[a];nextadj[a]=m;}
  adj=nextadj;sel|=bit(v);chosen.push_back(v);
 }
 return true;
}
int main(int argc,char**argv){
 if(argc!=4){cerr<<"usage: search_prefix n target sym(0/1) < prefix-list\n";return 2;}
 n=atoi(argv[1]);K=atoi(argv[2]);sym=atoi(argv[3]);stopfirst=false;
 if(n<2||n>5||K<4||K>n*n*n)return 2;
 setup();prepare_maps();string line;uint64_t total=0,wt=0;
 while(getline(cin,line)){
  if(line.empty())continue;vector<int> prefix;istringstream input(line);string tok;
  while(getline(input,tok,':')){int v=stoi(tok);if(v<0||v>=N||(!prefix.empty()&&v<=prefix.back()))return 2;prefix.push_back(v);}
  if(prefix.empty()||prefix.size()>=size_t(K))return 2;
  auto start=chrono::steady_clock::now();nodes=solutions=weighted=0;first=true;
  Mask sel,cand;array<Mask,125> adj;
  if(start_prefix(prefix,sel,cand,adj))dfs_fast(sel,cand,adj);
  auto ms=chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now()-start).count();
  cout<<"PART "<<line<<" EXHAUSTED nodes="<<nodes<<endl;
  cout<<"COUNTS part="<<line<<" solutions="<<solutions<<" weighted="<<weighted<<" ms="<<ms<<endl;
  total+=solutions;wt+=weighted;
 }
 cout<<"TOTAL solutions="<<total<<" weighted="<<wt<<endl;
}
