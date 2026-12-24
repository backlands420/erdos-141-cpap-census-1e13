// independent CPAP census with own segmented sieve over (lo,hi], seeded by own trial back-scan. usage: own141 lo hi
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>
typedef uint64_t u64;
static bool isp(u64 n){if(n<2)return false;if(n%2==0)return n==2;for(u64 d=3;d*d<=n;d+=2)if(n%d==0)return false;return true;}
int main(int c,char**v){u64 lo=strtoull(v[1],0,10),hi=strtoull(v[2],0,10);
 std::vector<u64> pre; for(u64 x=lo; x>=2 && pre.size()<14; x--) if(isp(x)) pre.push_back(x);
 u64 r=sqrtl((long double)hi+2000)+2; std::vector<char> s(r+1,1);std::vector<u64> P;for(u64 i=3;i<=r;i+=2)if(s[i]){P.push_back(i);for(u64 j=i*i;j<=r;j+=2*i)s[j]=0;}
 u64 W[12]={0},B[12]={0},F[12]={0}; u64 last=0,lg=0,cnt=0; int run=1;
 auto in=[&](u64 x){return x>lo&&x<=hi;};
 auto step=[&](u64 q){ if(last){u64 g=q-last; if(g==lg)run++; else{ if(run>=3&&in(last))B[run<11?run:11]++; run=2;} lg=g;
   if(in(q)){cnt++; for(int k=3;k<=run&&k<=11;k++){W[k]++; if(!F[k])F[k]=q-(k-1)*g;}}} else { if(in(q))cnt++; run=1;} last=q;};
 for(int i=(int)pre.size()-1;i>=0;i--) step(pre[i]);
 if(lo<2) step(2);
 const u64 SEG=1<<19; std::vector<uint8_t> b(SEG); u64 base=(lo/2)*2+1; if(base<3)base=3;
 std::vector<u64> nx(P.size()); for(size_t i=0;i<P.size();i++){u64 p=P[i],m=p*p; if(m<base){m=(base+p-1)/p*p; if(m%2==0)m+=p;} nx[i]=(m-base)/2;}
 bool done=false;
 for(u64 st=base;!done;st+=2*SEG){memset(b.data(),0,SEG);
  for(size_t i=0;i<P.size();i++){u64 j=nx[i],p=P[i]; for(;j<SEG;j+=p)b[j]=1; nx[i]=j-SEG;}
  for(u64 i=0;i<SEG;i++) if(!b[i]){u64 q=st+2*i; if(q<=lo)continue; step(q); if(q>hi){done=true;break;}}}
 printf("lo %lu hi %lu cnt %lu\n",lo,hi,cnt); for(int k=3;k<=11;k++)printf("k %d win %lu blk %lu first %lu\n",k,W[k],B[k],F[k]);}
