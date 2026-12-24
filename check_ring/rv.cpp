// Referee's independent CPAP census. Own segmented odd-only sieve over [A, B] with A = max(0, lo-6000), B = hi+6000.
// For every prime q in (lo,hi]: window of k terms ending at q counted if the last k-1 gaps are equal.
// Maximal block ending at p in (lo,hi]: length L>=3 of the maximal equal-gap run ending at p, with next gap != that gap.
// Implemented over a ring buffer of the last 32 primes; full gap comparison each time (no run state).
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <cmath>
typedef uint64_t u64;
int main(int argc,char**argv){
  u64 lo=strtoull(argv[1],0,10), hi=strtoull(argv[2],0,10);
  const char* dump = argc>3?argv[3]:nullptr; FILE* D = dump?fopen(dump,"w"):nullptr;
  u64 A = lo>6000? lo-6000:0, B = hi+6000;
  u64 r = (u64)sqrtl((long double)B)+1; while(r*r<=B) r++;
  std::vector<uint8_t> sm(r+1,1); std::vector<u64> bp;
  for(u64 i=2;i<=r;i++) if(sm[i]){ bp.push_back(i); for(u64 j=i*i;j<=r;j+=i) sm[j]=0; }
  const u64 RB=32; u64 ring[RB]; u64 n=0; // n primes seen
  u64 W[16]={0},BL[16]={0},cnt=0, first[16]={0};
  auto P=[&](u64 back)->u64{ return ring[(n-1-back)%RB]; }; // back=0 newest
  auto push=[&](u64 q){
    ring[n%RB]=q; n++;
    if(q>lo && q<=hi){ cnt++;
      // windows ending at q
      if(n>=3){ u64 g=P(0)-P(1); int k=2; while((u64)k<n && k<16 && P(k-1)-P(k)==g) k++; // k = number of primes in equal-gap run ending at q (capped)
        for(int j=3;j<=k && j<=15;j++){ W[j]++; if(!first[j]) first[j]=q-(u64)(j-1)*g; }
        if(k>=6 && D) fprintf(D,"%llu %llu %d\n",(unsigned long long)(q-(u64)(k-1)*g),(unsigned long long)g,k);
      }
    }
    // block ending at p=P(1) given next prime q=P(0)
    if(n>=4){ u64 p=P(1); if(p>lo && p<=hi){ u64 g=P(1)-P(2); if(P(0)-P(1)!=g){ int L=2; while((u64)(L)<n-1 && L<16 && P(L)-P(L+1)==g) L++; if(L>=3) BL[L<15?L:15]++; } } }
  };
  // segmented sieve over [A,B]
  if(A<=2 && 2<=B) push(2);
  u64 s0 = A|1; if(s0<3) s0=3;
  const u64 SEG=1<<21; std::vector<uint8_t> seg(SEG);
  for(u64 st=s0; st<=B; st+=2*SEG){
    u64 en = st+2*SEG-2; if(en>B) en=B|1; if(en>B) en-=2;
    u64 len=(en-st)/2+1; memset(seg.data(),1,len);
    for(size_t i=1;i<bp.size();i++){ u64 p=bp[i]; if(p*p>en) break;
      u64 m = (st+p-1)/p*p; if(m<p*p) m=p*p; if((m&1)==0) m+=p;
      for(u64 j=(m-st)/2;j<len;j+=p) seg[j]=0; }
    for(u64 i=0;i<len;i++) if(seg[i]){ u64 q=st+2*i; if(q>1) push(q); }
  }
  printf("lo %llu hi %llu cnt %llu\n",(unsigned long long)lo,(unsigned long long)hi,(unsigned long long)cnt);
  for(int k=3;k<=11;k++) printf("k %d win %llu blk %llu first %llu\n",k,(unsigned long long)W[k],(unsigned long long)BL[k],(unsigned long long)first[k]);
  if(D) fclose(D);
}
