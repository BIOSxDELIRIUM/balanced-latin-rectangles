/* Exact minimum imbalance of k x n Latin rectangles.  Proves: no rectangle has 3*I < beta (beta must be even).

   Point of symbol u: (c_1(u)=u, c_2(u), ..., c_k(u)), its column in every row.
   e(u,w) = 3 d(u,w) - k(n+1);  3I = sum |e| = 2 sum e+ = 2 sum e-,  so 3I is even.

   Lower bound.  For weights (a,b) with a+b = 2s we have 3I = (a sum e+ + b sum e-)/s.  Hence s*3I is at least
     (placed pairs) + (for every unplaced symbol the cheapest of its remaining places against the placed symbols)
     + m * (number of unplaced pairs),   m = min of a e+ + b e- over all feasible distances.
   Seven weight pairs are used at once.  A place whose own cost exceeds the remaining slack is removed.

   Symmetry.  Permuting rows and reversing the columns keep I.  Among the 2k extreme points (row i, column 1 or n) we take
   the one with the lexicographically smallest sorted tuple of the other coordinates as (row 1, column 1).

   Branching: on the symbol, or on the cell (row, column), that has the fewest candidates.
   Build:  cc -O3 -march=native -DK=3 -DN=10 -o exact_3_10 exact.c -lpthread
   Usage:  exact_3_10 BETA THREADS [SECONDS, 0 = no limit] [DEPTH of the split between threads, default 2]  */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <pthread.h>
#include <stdatomic.h>
#include <time.h>
#ifndef K
#define K 3
#endif
#ifndef N
#define N 10
#endif
#define R (K-1)
#define T3 (K*(N+1))
#define MAXQ 7000
_Static_assert((K-1)*N<=64,"cell mask does not fit");
static int Q;static int8_t q_[MAXQ][R];static uint64_t qm[MAXQ];static uint8_t *TD;   /* places, masks of cells (row,column), sums of |differences| */
typedef struct{int16_t q,a,p;}It;                       /* place, sum |e| and sum e+ against placed symbols */
typedef struct{int A,P,r;int un[N];int len[N];It *L[N];}Nd;
static int beta;static atomic_llong nodes,sols;static atomic_int bestf;static pthread_mutex_t mx=PTHREAD_MUTEX_INITIALIZER;
#define NC 7
static const int CA[NC]={1,2,0,2,4,1,3},CB[NC]={1,0,2,4,2,3,1},CS[NC]={1,1,1,3,3,2,2};static int CM[NC];
static atomic_char *claim;static int CL=1<<22,DEPTH=2;static double tl;static time_t t0;static atomic_int stop;
typedef struct{It *buf[N+1];long long nd,id;int sym[N],pl[N];}Th;
static void found(Th*t,int d,int tot){pthread_mutex_lock(&mx);if(tot<atomic_load(&bestf)){atomic_store(&bestf,tot);printf("FOUND 3I=%d:",tot);for(int i=0;i<d;i++){printf(" (%d",t->sym[i]+1);for(int j=0;j<R;j++)printf(",%d",q_[t->pl[i]][j]+1);printf(")");}printf("\n");fflush(stdout);}pthread_mutex_unlock(&mx);atomic_fetch_add(&sols,1);}
static void rec(Th*t,Nd*x,int d);
static void child(Th*t,Nd*x,int d,int iw,It v){
  Nd y;int w=x->un[iw];y.A=x->A+v.a;y.P=x->P+v.p;y.r=x->r-1;t->sym[d]=w;t->pl[d]=v.q;
  if(y.r==0){if(y.A<beta)found(t,d+1,y.A);return;}
  It*b=t->buf[d+1];int c=0;const uint8_t*td=TD+(size_t)v.q*Q;uint64_t m=qm[v.q];
  for(int i=0;i<x->r;i++){if(i==iw)continue;int z=x->un[i],dd=3*abs(z-w)-T3;It*o=b,*L=x->L[i];int l=x->len[i];
    for(int j=0;j<l;j++){int q=L[j].q;if(qm[q]&m)continue;int e=dd+3*td[q];b->q=q;b->a=L[j].a+(e<0?-e:e);b->p=L[j].p+(e>0?e:0);b++;}
    if(b==o)return;y.un[c]=z;y.L[c]=o;y.len[c++]=b-o;}
  rec(t,&y,d+1);}
static void rec(Th*t,Nd*x,int d){
  if(atomic_load_explicit(&stop,memory_order_relaxed))return;t->nd++;
  int r=x->r,B=beta-2,pr=r*(r-1)/2,ch=1;
  while(ch){ch=0;int mn[N][NC],tot[NC];
    for(int c=0;c<NC;c++)tot[c]=CA[c]*x->P+CB[c]*(x->A-x->P)+CM[c]*pr;
    for(int i=0;i<r;i++){int m[NC];for(int c=0;c<NC;c++)m[c]=1<<29;It*L=x->L[i];int l=x->len[i];
      for(int j=0;j<l;j++){int p=L[j].p,g=L[j].a-p;for(int c=0;c<NC;c++){int v=CA[c]*p+CB[c]*g;if(v<m[c])m[c]=v;}}
      for(int c=0;c<NC;c++){mn[i][c]=m[c];tot[c]+=m[c];}}
    int sl[NC];for(int c=0;c<NC;c++){sl[c]=CS[c]*B-tot[c];if(sl[c]<0)return;}
    for(int i=0;i<r;i++){It*L=x->L[i];int l=x->len[i],o=0;int lim[NC];for(int c=0;c<NC;c++)lim[c]=mn[i][c]+sl[c];
      for(int j=0;j<l;j++){int p=L[j].p,g=L[j].a-p,ok=1;for(int c=0;c<NC;c++)ok&=(CA[c]*p+CB[c]*g<=lim[c]);L[o]=L[j];o+=ok;}
      if(!o)return;if(o<l){x->len[i]=o;if(o*8<l*7)ch=1;}}
  }
  if(d==DEPTH){long long id=t->id++;if(id>=CL){fprintf(stderr,"claim table too small\n");exit(4);}if(atomic_exchange(&claim[id],1))return;if(tl>0&&difftime(time(0),t0)>tl){atomic_store(&stop,1);return;}}
  int cnt[R][N];memset(cnt,0,sizeof cnt);uint64_t used=0;int bi=0,bl=1<<30;
  for(int i=0;i<r;i++){It*L=x->L[i];int l=x->len[i];if(l<bl){bl=l;bi=i;}for(int j=0;j<l;j++)for(int s=0;s<R;s++)cnt[s][q_[L[j].q][s]]++;}
  for(int i=0;i<d;i++)used|=qm[t->pl[i]];
  int bs=-1,bc=0;for(int s=0;s<R;s++)for(int c=0;c<N;c++)if(!(used>>(s*N+c)&1)){if(!cnt[s][c])return;if(cnt[s][c]<bl){bl=cnt[s][c];bs=s;bc=c;}}
  if(bs<0){It*L=x->L[bi];int l=x->len[bi];for(int j=0;j<l;j++)child(t,x,d,bi,L[j]);}
  else for(int i=0;i<r;i++){It*L=x->L[i];int l=x->len[i];for(int j=0;j<l;j++)if(q_[L[j].q][bs]==bc)child(t,x,d,i,L[j]);}
}
static int cmp(const int*a,const int*b){for(int i=0;i<R;i++)if(a[i]!=b[i])return a[i]<b[i]?-1:1;return 0;}
static void srt(int*a){for(int i=1;i<R;i++)for(int j=i;j&&a[j]<a[j-1];j--){int z=a[j];a[j]=a[j-1];a[j-1]=z;}}
static int okend(int w,int q,const int*T1){int x[K];x[0]=w;for(int i=0;i<R;i++)x[i+1]=q_[q][i];   /* extreme points must not be smaller than T1 */
  for(int i=0;i<K;i++){int o[R],c;if(x[i]==0&&!(i==0&&w==0)){c=0;for(int j=0;j<K;j++)if(j!=i)o[c++]=x[j];srt(o);if(cmp(o,T1)<0)return 0;}
    if(x[i]==N-1){c=0;for(int j=0;j<K;j++)if(j!=i)o[c++]=N-1-x[j];srt(o);if(cmp(o,T1)<0)return 0;}}return 1;}
static void*run(void*a){Th*t=calloc(1,sizeof(Th));for(int i=0;i<=N;i++)t->buf[i]=malloc(sizeof(It)*(size_t)Q*N);
  for(int z=0;z<Q;z++){int T1[R],ok=1;for(int i=0;i<R;i++){T1[i]=q_[z][i];if(T1[i]==0||(i&&T1[i]<=T1[i-1]))ok=0;}if(!ok||!okend(0,z,T1))continue;
    Nd x;x.A=x.P=0;x.r=N;It*b=t->buf[0];for(int w=0;w<N;w++){x.un[w]=w;x.L[w]=b;for(int q=0;q<Q;q++){if(w==0?q!=z:0)continue;int bad=0;for(int i=0;i<R;i++)bad|=q_[q][i]==w;if(bad||(w&&!okend(w,q,T1)))continue;b->q=q;b->a=b->p=0;b++;}x.len[w]=b-x.L[w];if(!x.len[w])goto nx;}
    child(t,&x,0,0,x.L[0][0]);nx:;}
  atomic_fetch_add(&nodes,t->nd);return 0;}
int main(int c,char**v){beta=atoi(v[1]);if(beta&1){fprintf(stderr,"beta must be even: 3I is always even\n");return 5;}int nt=atoi(v[2]);tl=c>3?atof(v[3]):0;if(c>4)DEPTH=atoi(v[4]);
  int p[R];int tot=1;for(int i=0;i<R;i++)tot*=N;for(int z=0;z<tot;z++){int y=z,ok=1;for(int i=0;i<R;i++){p[i]=y%N;y/=N;}for(int i=0;i<R;i++)for(int j=0;j<i;j++)ok&=p[i]!=p[j];if(!ok)continue;qm[Q]=0;for(int i=0;i<R;i++){q_[Q][i]=p[i];qm[Q]|=1ull<<(i*N+p[i]);}Q++;}
  TD=malloc((size_t)Q*Q);for(int a=0;a<Q;a++)for(int b=0;b<Q;b++){int s=0;for(int i=0;i<R;i++)s+=abs(q_[a][i]-q_[b][i]);TD[(size_t)a*Q+b]=s;}
  for(int i=0;i<NC;i++){int m=1<<29;for(int dd=K;dd<=K*(N-1);dd++){int e=3*dd-T3,w=CA[i]*(e>0?e:0)+CB[i]*(e<0?-e:0);if(w<m)m=w;}CM[i]=m;}
  claim=calloc(CL,1);atomic_store(&bestf,1<<30);t0=time(0);struct timespec a,b;clock_gettime(CLOCK_MONOTONIC,&a);
  pthread_t h[256];for(long i=0;i<nt;i++)pthread_create(h+i,0,run,0);for(int i=0;i<nt;i++)pthread_join(h[i],0);clock_gettime(CLOCK_MONOTONIC,&b);
  printf("%dx%d beta=%d places=%d nodes=%lld time=%.1fs threads=%d: %s\n",K,N,beta,Q,(long long)nodes,(b.tv_sec-a.tv_sec)+(b.tv_nsec-a.tv_nsec)/1e9,nt,atomic_load(&stop)?"NOT FINISHED":atomic_load(&sols)?"a rectangle exists":"PROVED: no rectangle with 3I < beta");}
