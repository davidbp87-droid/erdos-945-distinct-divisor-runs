/* Alternative census implementation (cross-check, lo must be 1):
   tau by linear sieve, a different algorithm from the segmented
   trial division in census.c.  Memory ~6 bytes per integer, so it
   is used here up to 2e7 (past the first length-13 record). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
int main(int argc,char**argv){
 if(argc<3){fprintf(stderr,"usage: %s 1 hi\n",argv[0]);return 2;}
 uint64_t lo=strtoull(argv[1],0,10), hi=strtoull(argv[2],0,10);
 if(lo!=1){fprintf(stderr,"lo must be 1\n");return 2;}
 uint32_t N=(uint32_t)hi;
 uint32_t *tau=malloc(((size_t)N+1)*4);
 uint8_t *expv=calloc((size_t)N+1,1), *comp=calloc((size_t)N+1,1);
 uint32_t *primes=malloc(((size_t)N/10+100)*4); int np=0;
 tau[0]=0; if(N>=1)tau[1]=1;
 for(uint32_t i=2;i<=N;i++){
   if(!comp[i]){primes[np++]=i;expv[i]=1;tau[i]=2;}
   for(int j=0;j<np;j++){uint64_t v=(uint64_t)i*primes[j]; if(v>N)break;
     comp[v]=1;
     if(i%primes[j]==0){expv[v]=expv[i]+1;tau[v]=tau[i]/(expv[i]+1)*(expv[i]+2);break;}
     expv[v]=1;tau[v]=tau[i]*2;
   }
 }
 static int64_t lastpos[200000]; for(int i=0;i<200000;i++)lastpos[i]=-1;
 int64_t left=1; long best=0; uint64_t bestl=1; long cnt[64]={0};
 uint64_t firststart[64]={0};
 for(uint64_t x=1;x<=hi;x++){uint32_t t=tau[x];
   if(t>=200000){fprintf(stderr,"tau overflow\n");return 3;}
   if(lastpos[t]>=left) left=lastpos[t]+1;
   lastpos[t]=(int64_t)x; long len=(long)(x-(uint64_t)left+1);
   if(len<64){cnt[len]++; if(!firststart[len])firststart[len]=(uint64_t)left;}
   if(len>best){best=len;bestl=(uint64_t)left;printf("record len=%ld start=%llu end=%llu\n",best,(unsigned long long)left,(unsigned long long)x);fflush(stdout);}
 }
 printf("range %llu %llu best %ld start %llu\n",(unsigned long long)lo,(unsigned long long)hi,best,(unsigned long long)bestl);
 for(int l=1;l<25;l++) if(cnt[l])printf("exact_run_len %d endings %ld first_start %llu\n",l,cnt[l],(unsigned long long)firststart[l]);
 return 0;
}
