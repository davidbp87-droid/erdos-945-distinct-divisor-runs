/* Segmented census for Erdos #945.
   Usage: census lo hi
   Computes tau(n) for lo<=n<=hi by segmented trial division by all
   primes <= sqrt(hi) (remainder >1 is prime, contributing factor 2),
   then scans with a last-occurrence sliding window: at each x the
   longest suffix ending at x with pairwise distinct tau values.
   Prints each new record length with its first start, the maximum
   over the range, and for each length L the number of endpoints x
   whose maximal distinct suffix has length exactly L, with the
   first such start.  Note: windows crossing lo are not seen, so
   exact F(x) claims use lo=1.  tau stored in uint32; scan aborts if tau>=200000
   lastpos is sized generously. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
int main(int argc,char**argv){
 if(argc<3){fprintf(stderr,"usage: %s lo hi\n",argv[0]);return 2;}
 uint64_t lo=strtoull(argv[1],0,10), hi=strtoull(argv[2],0,10);
 uint64_t sq=sqrt((double)hi)+2;
 char *comp=calloc(sq+1,1); uint32_t *primes=malloc((sq+100)*4); int np=0;
 for(uint64_t i=2;i<=sq;i++) if(!comp[i]){primes[np++]=(uint32_t)i; if(i*i<=sq) for(uint64_t j=i*i;j<=sq;j+=i) comp[j]=1;}
 fprintf(stderr,"primes %d up to %llu\n",np,(unsigned long long)sq);
 const int SEG=1<<22;
 uint64_t *rem=malloc((size_t)SEG*8); uint32_t *tau=malloc((size_t)SEG*4);
 static int64_t lastpos[200000]; for(int i=0;i<200000;i++)lastpos[i]=-1;
 int64_t left=(int64_t)lo; long best=0; uint64_t bestl=lo; long cnt[64]={0};
 // record first start for each length (window ending earliest with that exact current run length)
 uint64_t firststart[64]={0};
 for(uint64_t s=lo;s<=hi;s+=SEG){
   int n=SEG; if(s+n-1>hi)n=(int)(hi-s+1);
   for(int i=0;i<n;i++){rem[i]=s+i;tau[i]=1;}
   for(int pi=0;pi<np;pi++){uint64_t p=primes[pi];
     uint64_t r=s%p; uint64_t start=r? s+(p-r):s;
     for(uint64_t m=start;m<s+(uint64_t)n;m+=p){int i=(int)(m-s); uint64_t v=rem[i]/p; int e=1; while(v%p==0){v/=p;e++;} rem[i]=v; tau[i]*=(uint32_t)(e+1);}
   }
   for(int i=0;i<n;i++){uint64_t x=s+i; uint32_t t=tau[i]; if(rem[i]>1)t*=2; if(t>=200000){fprintf(stderr,"tau overflow\n");return 3;}
     if(lastpos[t]>=left) left=lastpos[t]+1;
     lastpos[t]=(int64_t)x; long len=(long)(x-(uint64_t)left+1); if(len<64){cnt[len]++; if(!firststart[len])firststart[len]=(uint64_t)left;}
     if(len>best){best=len;bestl=(uint64_t)left;printf("record len=%ld start=%llu end=%llu\n",best,(unsigned long long)left,(unsigned long long)x);fflush(stdout);}
   }
   if((s-lo)%(SEG*50ULL)==0) fprintf(stderr,"at %llu best %ld\n",(unsigned long long)s,best);
 }
 printf("range %llu %llu best %ld start %llu\n",(unsigned long long)lo,(unsigned long long)hi,best,(unsigned long long)bestl);
 for(int l=1;l<25;l++) if(cnt[l])printf("exact_run_len %d endings %ld first_start %llu\n",l,cnt[l],(unsigned long long)firststart[l]);
 return 0;
}
