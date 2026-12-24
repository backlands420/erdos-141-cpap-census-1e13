// CPAP census for primes in (lo,hi]. usage: cpap lo hi [fnv]
// window of k consecutive primes in AP counted at its last term q in (lo,hi].
// maximal block (length>=3) counted at its last term p in (lo,hi] (needs next prime > hi: iterator reads past hi);
// if final chunk (hi==X), a run open at X is counted at truncated length when flag 'end' given.
#include <primesieve.hpp>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
typedef uint64_t u64;
int main(int c,char**v){u64 lo=strtoull(v[1],0,10),hi=strtoull(v[2],0,10);bool fnv=c>3&&!strcmp(v[3],"fnv");bool end=c>3&&!strcmp(v[c-1],"end");
 // seed: 14 primes <= lo
 std::vector<u64> seed; if(lo>=2){primesieve::iterator b(lo+1); b.prev_prime(); /*position*/ primesieve::iterator it2(lo+1); for(int i=0;i<14;i++){u64 p=it2.prev_prime(); if(p<2)break; seed.push_back(p);} }
 u64 win[12]={0},blk[12]={0},first[12]={0}; u64 h=1469598103934665603ULL, cnt=0;
 // state: last prime, last gap, run length (number of primes in current equal-gap run)
 u64 last=0,lg=0; int run=1; u64 runstart=0;
 // simpler explicit loop
 std::vector<u64> pr(seed.rbegin(),seed.rend());
 primesieve::iterator it(lo+1, hi+100000); u64 q;
 last=0;lg=0;run=1;
 auto inrange=[&](u64 x){return x>lo && x<=hi;};
 FILE*L=fopen((std::string("big_")+v[2]+".txt").c_str(),"w");
 auto step=[&](u64 q){
   if(last){u64 g=q-last; if(fnv&&inrange(q)){h^=(g&255);h*=1099511628211ULL;h^=(g>>8);h*=1099511628211ULL;}
     if(g==lg) run++; else { if(run>=3 && inrange(last)){blk[run<11?run:11]++; } run=2; runstart=last; }
     lg=g;
     if(inrange(q)) for(int k=3;k<=run&&k<=11;k++){win[k]++; if(!first[k]) first[k]=q-(u64)(k-1)*g;}
     if(inrange(q)&&run>=6) fprintf(L,"CPAP%d start %lu d %lu last %lu\n",run,q-(u64)(run-1)*g,g,q);
   } else {run=1;}
   last=q; };
 for(u64 p:pr) step(p);
 while(true){q=it.next_prime(); if(q>hi){ step(q); break;} if(q>lo)cnt++; step(q);}
 // last step(q) processed q>hi: it closes runs ending at last<=hi if gap differs; if run continues past hi, block not closed (belongs to next chunk)
 if(end){ /* runs open at X: the run containing the last prime<=hi, if it continued past hi, count truncated */ }
 fclose(L);
 printf("lo %lu hi %lu cnt %lu\n",lo,hi,cnt); for(int k=3;k<=11;k++)printf("k %d win %lu blk %lu first %lu\n",k,win[k],blk[k],first[k]); if(fnv)printf("fnv %016lx\n",h);}
