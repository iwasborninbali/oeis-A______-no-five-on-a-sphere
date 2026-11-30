#!/usr/bin/env python3
# Produce the exact derived sources used for the round-2 computations.
from pathlib import Path
s=Path('../search.cpp').read_text() if Path('../search.cpp').exists() else Path('../result/search.cpp').read_text()
s=s.replace('int N,n,dim,k;','bool strict=false; int N,n,dim,k;').replace('if(!g)continue;','if(!g){if(strict){U line=0;for(int j=0;j<N;j++)if(norm(cross(u,p[j]-p[a]))==0)line|=bit(j);if(pc(line)>k)cs.insert(line);}continue;}').replace('if(argc>3)target=atoi(argv[3]);','if(argc>3)target=atoi(argv[3]);if(argc>4)strict=atoi(argv[4]);')
Path('circle2.cpp').write_text(s)
s=Path('cubic2.cpp').read_text().replace('int N,n,target;','int N,n,target,second_start=0,second_limit=125;')
s=s.replace('bool dfs(int k,U s,U cand,const Graph&g)', 'bool dfs(int k,U s,U cand,Graph&g)')
s=s.replace('int order[125],colors[125],count=color(cand,g,order,colors);', '''// Peel vertices of insufficient degree and edges of insufficient common degree.
if(k>=3 && pc(cand)<need*4 && need>=3){bool changed=true;while(changed){changed=false;
for(U t=cand;t;t&=t-1){int v=lo(t);if(pc(g[v]&cand)<need-1){cand^=bit(v);changed=true;}}
if(pc(cand)<need)return false;
if(pc(cand)<need*2+5){for(U t=cand;t;){int v=lo(t);t&=t-1;for(U u=g[v]&t;u;u&=u-1){int w=lo(u);if(pc(g[v]&g[w]&cand)<need-2){g[v]&=~bit(w);g[w]&=~bit(v);changed=true;}}}}
}}
int order[125],colors[125],count=color(cand,g,order,colors);''')
s=s.replace('if(k<3){while(pc(cand)>=need){int v=lo(cand);cand^=bit(v);', 'if(k<3){while(pc(cand)>=need){int v=lo(cand);if(k==1&&v>=second_limit)break;cand^=bit(v);')
s=s.replace('for(int j=from;j<to;j++){int r=roots[j];', 'if(argc>6){assert(to==from+1);second_start=atoi(argv[6]);second_limit=atoi(argv[7]);}for(int j=from;j<to;j++){int r=roots[j];')
s=s.replace('U cand=all&~(bit(r+1)-1);','U cand=all&~(bit(max(r+1,second_start))-1);')
s=s.replace('cout<<"START root "<<j<<" index "<<r<<endl;', 'cout<<"START root "<<j<<" index "<<r<<" second range "<<second_start<<".."<<second_limit<<endl;')
s=s.replace('int v=lo(avail);order[k]=v;', 'int v=lo(avail);if(pc(avail)>2&&pc(avail)<50){int d=pc(g[v]&avail);for(U t=avail&(avail-1);t&&d;t&=t-1){int w=lo(t),e=pc(g[w]&avail);if(e<d){v=w;d=e;}}}order[k]=v;')
Path('cubic2plus.cpp').write_text(s)
# Resume support with the original (cheaper) coloring, without graph peeling.
s=Path('cubic2plus.cpp').read_text();base=Path('cubic2.cpp').read_text()
s=s.replace(s[s.index('int color('):s.index('bool dfs(')],base[base.index('int color('):base.index('bool dfs(')])
s=s.replace(s[s.index('// Peel vertices'):s.index('int order[125],colors[125],count=color')],'')
Path('cubic2resume.cpp').write_text(s)
