// The loop of max, several ways: nanoseconds a number, the fastest of the rounds.
//   cc -O3 -fno-strict-aliasing tries.c -o tries && ./tries
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <stdint.h>
#define N 1000000
typedef int64_t I_d; typedef int32_t I_f;
static double now(void){ struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t); return t.tv_sec*1e9+t.tv_nsec; }

#define ALL(T, S) \
/* as it is: a NaN is asked for at each number */ \
__attribute__((noinline)) T careful##S(T m0, const T* x, long n){ \
  T l[8]; long k=8; for(int t=0;t<8;t++) l[t]=x[t]; \
  for(;k+8<=n;k+=8) for(int t=0;t<8;t++) l[t]=(l[t]>x[k+t]||l[t]!=l[t])?l[t]:x[k+t]; \
  for(int t=0;t<8;t++) m0=(m0>l[t]||m0!=m0)?m0:l[t]; \
  for(;k<n;k++) m0=(m0>x[k]||m0!=m0)?m0:x[k]; return m0; } \
BLOCKS(T,S,8) BLOCKS(T,S,16) BLOCKS(T,S,32) TWO(T,S,8) TWO(T,S,16) TWO(T,S,32) FLAGS(T,S,8) FLAGS(T,S,16) FLAGS(T,S,32) SUM(T,S,8) SUM(T,S,16) SUM(T,S,32)

/* a block of 128: first the largest, then is there a NaN */
#define BLOCKS(T,S,L) __attribute__((noinline)) T blocks##L##S(T m0, const T* x, long n){ \
  T l[L]; long k=0; for(int t=0;t<L;t++) l[t]=x[t]; \
  for(;k+128<=n;k+=128){ const T* y=x+k; int bad=0; \
    for(int j=0;j<128;j++) bad|=(y[j]!=y[j]); \
    if(bad) return careful##S(m0,x,n); \
    for(int j=0;j<128;j+=L) for(int t=0;t<L;t++) l[t]=l[t]>y[j+t]?l[t]:y[j+t]; } \
  for(int t=0;t<L;t++) m0=(m0>l[t]||m0!=m0)?m0:l[t]; \
  for(;k<n;k++) m0=(m0>x[k]||m0!=m0)?m0:x[k]; return m0; }
/* the lanes in a copy of their own for each block, no memory the compiler has to keep */
#define TWO(T,S,L) __attribute__((noinline)) T two##L##S(T m0, const T* restrict x, long n){ \
  T l[L]; T b[L]; long k=0; for(int t=0;t<L;t++) {l[t]=x[t]; b[t]=0;} \
  for(;k+L<=n;k+=L){ for(int t=0;t<L;t++) l[t]=l[t]>x[k+t]?l[t]:x[k+t]; \
    for(int t=0;t<L;t++) b[t]=b[t]+x[k+t]*0; } \
  for(int t=0;t<L;t++) if(b[t]!=b[t]) return careful##S(m0,x,n); \
  for(int t=0;t<L;t++) m0=(m0>l[t]||m0!=m0)?m0:l[t]; \
  for(;k<n;k++) m0=(m0>x[k]||m0!=m0)?m0:x[k]; return m0; }
/* one pass, a NaN is kept in a second row of lanes */
#define FLAGS(T,S,L) __attribute__((noinline)) T flags##L##S(T m0, const T* restrict x, long n){ \
  T l[L]; T b[L]; long k=0; for(int t=0;t<L;t++) {l[t]=x[t]; b[t]=x[t];} \
  for(;k+L<=n;k+=L){ for(int t=0;t<L;t++) l[t]=l[t]>x[k+t]?l[t]:x[k+t]; \
    for(int t=0;t<L;t++) b[t]=x[k+t]==x[k+t]?b[t]:x[k+t]; } \
  for(int t=0;t<L;t++) if(b[t]!=b[t]) return careful##S(m0,x,n); \
  for(int t=0;t<L;t++) m0=(m0>l[t]||m0!=m0)?m0:l[t]; \
  for(;k<n;k++) m0=(m0>x[k]||m0!=m0)?m0:x[k]; return m0; }
/* the C compiler's vectors */
#define SUM(T,S,L) __attribute__((noinline)) T vec##L##S(T m0, const T* x, long n){ \
  typedef T V __attribute__((vector_size(16),aligned(sizeof(T)),may_alias)); typedef I_##S M __attribute__((vector_size(16))); \
  enum {W=16/sizeof(T), R=L/W}; V l[R]; M b[R]; long k=0; \
  for(int r=0;r<R;r++){ l[r]=((const V*)x)[r]; b[r]=(M){0}; } \
  for(;k+L<=n;k+=L) for(int r=0;r<R;r++){ V y=*(const V*)(x+k+r*W); M c=l[r]>y; l[r]=(V)((c&(M)l[r])|(~c&(M)y)); b[r]|=(y!=y); } \
  M a=(M){0}; for(int r=0;r<R;r++) a|=b[r]; for(int t=0;t<W;t++) if(a[t]) return careful##S(m0,x,n); \
  for(int r=0;r<R;r++) for(int t=0;t<W;t++){ T v=l[r][t]; m0=(m0>v||m0!=m0)?m0:v; } \
  for(;k<n;k++) m0=(m0>x[k]||m0!=m0)?m0:x[k]; return m0; }
ALL(double,d) ALL(float,f)
/* the same, four registers under four names, so that gcc keeps them out of memory */
#define NAMED(T,S) __attribute__((noinline)) T named##S(T m0, const T* x, long n){ \
  typedef T V __attribute__((vector_size(16),aligned(sizeof(T)),may_alias)); typedef I_##S M __attribute__((vector_size(16))); \
  enum {W=16/sizeof(T)}; const V z={0}; long k=0; \
  V a0=((const V*)x)[0],a1=((const V*)x)[1],a2=((const V*)x)[2],a3=((const V*)x)[3],b0=z,b1=z,b2=z,b3=z; \
  for(;k+4*W<=n;k+=4*W){ V y0=*(const V*)(x+k),y1=*(const V*)(x+k+W),y2=*(const V*)(x+k+2*W),y3=*(const V*)(x+k+3*W); \
   PICK(a0,y0) PICK(a1,y1) PICK(a2,y2) PICK(a3,y3) b0+=y0*z; b1+=y1*z; b2+=y2*z; b3+=y3*z; } \
  b0+=b1+b2+b3; for(int t=0;t<W;t++) if(b0[t]!=b0[t]) return careful##S(m0,x,n); \
  V l[4]={a0,a1,a2,a3}; for(int r=0;r<4;r++) for(int t=0;t<W;t++){ T v=l[r][t]; m0=(m0>v||m0!=m0)?m0:v; } \
  for(;k<n;k++) m0=(m0>x[k]||m0!=m0)?m0:x[k]; return m0; }
#define PICK(a,y) { M c=a>y; a=(V)((c&(M)a)|(~c&(M)y)); }
NAMED(double,d) NAMED(float,f)
/* plain numbers with eight names */
#define EIGHT(T,S) __attribute__((noinline)) T eight##S(T m0, const T* restrict x, long n){ \
  T a0=x[0],a1=x[1],a2=x[2],a3=x[3],a4=x[4],a5=x[5],a6=x[6],a7=x[7]; T b0=0,b1=0,b2=0,b3=0,b4=0,b5=0,b6=0,b7=0; long k=0; \
  for(;k+8<=n;k+=8){ P1(0) P1(1) P1(2) P1(3) P1(4) P1(5) P1(6) P1(7) Q1(0) Q1(1) Q1(2) Q1(3) Q1(4) Q1(5) Q1(6) Q1(7) } \
  b0+=b1+b2+b3+b4+b5+b6+b7; if(b0!=b0) return careful##S(m0,x,n); T l[8]={a0,a1,a2,a3,a4,a5,a6,a7}; \
  for(int t=0;t<8;t++) m0=(m0>l[t]||m0!=m0)?m0:l[t]; \
  for(;k<n;k++) m0=(m0>x[k]||m0!=m0)?m0:x[k]; return m0; }
#define P1(t) a##t=a##t>x[k+t]?a##t:x[k+t];
#define Q1(t) b##t+=x[k+t]*0;
EIGHT(double,d) EIGHT(float,f)

#define RUN(name,T,x) do{ double out[3]; long sizes[3]={100,1000,N}; for(int s=0;s<3;s++){ long n=sizes[s]; int rep=N/n*(n<N?1:2); double best=1e30; T a=0; \
   for(int r=0;r<12;r++){ double t0=now(); for(int q=0;q<rep;q++){ a=name(-INFINITY,x,n); __asm__ volatile(""::"r"(&a),"r"(x):"memory"); } double t=(now()-t0)/rep/n; if(t<best)best=t; } \
   out[s]=best; T want=n==N?big_##T:careful_##T(x,n); if(a!=want) printf("WRONG "); } printf("%-10s %6.3f %6.3f %6.3f\n",#name,out[0],out[1],out[2]); }while(0)
static double big_double; static float big_float;
static double careful_double(double*x,long n){return carefuld(-INFINITY,x,n);} static float careful_float(float*x,long n){return carefulf(-INFINITY,x,n);}
int main(void){ double*d=malloc(8*N+64); float*f=malloc(4*N+64); srand(1);
  for(long i=0;i<N;i++){ d[i]=rand()/(double)RAND_MAX-0.5; f[i]=(float)d[i]; }
  big_double=carefuld(-INFINITY,d,N); big_float=carefulf(-INFINITY,f,N);
  printf("%-10s %6s %6s %6s\n","","100","1000","1M");
#define EACH(S,T,x) RUN(careful##S,T,x); RUN(blocks8##S,T,x); RUN(blocks16##S,T,x); RUN(blocks32##S,T,x); RUN(two8##S,T,x); RUN(two16##S,T,x); RUN(two32##S,T,x); RUN(flags8##S,T,x); RUN(flags16##S,T,x); RUN(flags32##S,T,x); RUN(vec8##S,T,x); RUN(vec16##S,T,x); RUN(vec32##S,T,x); RUN(named##S,T,x); RUN(eight##S,T,x);
  EACH(d,double,d) EACH(f,float,f) return 0; }
