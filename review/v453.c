// Independent check of #453: from i, binary-search the largest j with p[n-i]*p[n+j]<=p[n]^2; all i..j then fail.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint64_t u64; typedef uint32_t u32;
int main(int argc,char**argv){
  u64 N=strtoull(argv[1],0,10), LIM=strtoull(argv[2],0,10);
  u32*p=malloc(4*(2*N+2)); u64 k=0; u32 S=1<<18; char*seg=malloc(S); u64 r=65600; u32*sp=malloc(4*10000); int ns=0; char*c=calloc(r,1);
  for(u64 i=2;i<r;i++) if(!c[i]){sp[ns++]=i; for(u64 j=i*i;j<r;j+=i)c[j]=1;}
  for(u64 lo=2;lo<LIM&&k<2*N;lo+=S){ for(u32 i=0;i<S;i++)seg[i]=0; for(int a=0;a<ns;a++){u64 q=sp[a]; u64 s=(lo+q-1)/q*q; if(s<q*q)s=q*q; for(u64 j=s;j<lo+S;j+=q)seg[j-lo]=1;} for(u32 i=0;i<S&&k<2*N;i++) if(!seg[i]) p[++k]=lo+i; }
  u64 bad=0,d=10,mw=0;
  for(u64 n=2;n<=N;n++){
    u64 sq=(u64)p[n]*p[n], i=1, w=0;
    while(i<n){ u64 q=sq/p[n-i]; // largest index m in [n, 2n-1] with p[m]<=q
      u64 step=1, lo=n; while(lo+step<=2*n-1 && p[lo+step]<=q){lo+=step; step*=2;} while(step>1){step/=2; if(lo+step<=2*n-1 && p[lo+step]<=q) lo+=step;}
      u64 j=lo-n; if(j<i){w=i;break;} i=j+1; }
    if(!w)bad++; else if(w>mw){mw=w; printf("record n=%llu p=%u i=%llu\n",(unsigned long long)n,p[n],(unsigned long long)w);}
    if(n==d||n==N){printf("N=%llu p_N=%u bad=%llu maxwit=%llu\n",(unsigned long long)n,p[n],(unsigned long long)bad,(unsigned long long)mw); if(n==d)d*=10;}
  }
}
