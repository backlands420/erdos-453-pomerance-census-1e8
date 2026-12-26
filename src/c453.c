// Erdos #453: n is "bad" if p_{n-i}p_{n+i} <= p_n^2 for all 1<=i<n. Block skipping: for i in [a,b], p_{n-i}p_{n+i} <= p_{n-a}p_{n+b}.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef uint64_t u64; typedef uint32_t u32; typedef unsigned __int128 u128;
int main(int argc,char**argv){
  u64 N=strtoull(argv[1],0,10); u64 need=2*N; u64 LIM=strtoull(argv[2],0,10); // p_{2N} < LIM < 2^32
  unsigned char*c=calloc(LIM/16+1,1); // odd-only bitset
  for(u64 i=3;i*i<LIM;i+=2) if(!(c[i>>4]>>((i>>1)&7)&1)) for(u64 j=i*i;j<LIM;j+=2*i) c[j>>4]|=1<<((j>>1)&7);
  u32*p=malloc(4*(need+2)); u64 k=1; p[1]=2; for(u64 i=3;i<LIM&&k<need;i+=2) if(!(c[i>>4]>>((i>>1)&7)&1)) p[++k]=i;
  if(k<need){fprintf(stderr,"LIM too small %llu\n",(unsigned long long)k);return 1;} free(c);
  u32*w=calloc(N+1,4); // least witness, 0 if bad
  #pragma omp parallel for schedule(dynamic,4096)
  for(u64 n=2;n<=N;n++){
    u64 pn=p[n]; u64 sq=pn*pn; u64 i=1;
    // direct scan for small i, then doubling blocks
    for(;i<=64&&i<n;i++) if((u64)p[n-i]*p[n+i]>sq){w[n]=i;break;}
    if(w[n]) continue;
    u64 len=64;
    while(i<n){
      u64 b=i+len-1; if(b>n-1)b=n-1;
      if((u64)p[n-i]*p[n+b]<=sq){ i=b+1; len*=2; continue; }
      if(len<=16){ for(;i<=b;i++) if((u64)p[n-i]*p[n+i]>sq){w[n]=i;break;} if(w[n])break; len*=2; continue; }
      len/=2;
    }
  }
  u64 bad=0,d=10,sumw=0,mw=0,mwn=0;
  for(u64 n=2;n<=N;n++){
    if(!w[n]) bad++; else { sumw+=w[n]; if(w[n]>mw){mw=w[n];mwn=n; printf("record n=%llu p=%u i=%llu\n",(unsigned long long)n,p[n],(unsigned long long)mw);} }
    if(n==d||n==N){ printf("N=%llu p_N=%u bad=%llu maxwit=%llu at_n=%llu meanwit=%.6f\n",(unsigned long long)n,p[n],(unsigned long long)bad,(unsigned long long)mw,(unsigned long long)mwn,(double)sumw/(n-1-bad)); if(n==d)d*=10; }
  }
}
