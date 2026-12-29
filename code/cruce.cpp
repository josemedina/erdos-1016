// Cruce independiente para el Erdős #1016 (validador, 28-dic). No comparte código con excl_astra, comprueba, el híbrido ni excl_neon.
// uso: cruce k n1 n2 U < diagramas        (n2 >= n1; excluye n en [n1, n2])
// Fase 1 (como corto.cpp): para L = 3..U elige un ciclo que dé L y fija sus arcos a valores >= 0 con suma exacta (sin enumerar
//   conjuntos de ceros). Un arco de B del testigo queda marcado >= 1. Fase 2: cada rama que llega a U se CIERRA desde ese mismo
//   estado con una búsqueda binaria completa (a_i = cota | a_i >= cota+1). Las ramas de la fase 1 cubren todas las soluciones,
//   así que «0 soluciones» es exclusión. ALL=1: lista todas (con repeticiones entre ramas: pasar por sort -u).
// Podas: (P1) nº de funciones lineales distintas y útiles >= max(s,n1)-2; (P2) Hall por prefijos en longitudes y déficits;
//   (P3) s <= n2. Nada más.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <vector>
#include <ctime>
using namespace std;
struct Cy{int M,c,B;};static int k,m,N1,N2,U,mate[24],ini;static vector<Cy> cy;static long nod1,nod2,hojas,sols;static bool todas,hallada;
[[noreturn]] static void muere(const char*s){fprintf(stderr,"ERROR %s\n",s);exit(3);}
static void dfs(int v,int vis,int M,int t,int ult,int prim){int w[3]={(v+1)%m,(v+m-1)%m,mate[v]},e[3]={v,(v+m-1)%m,m+min(v,mate[v])};
  for(int j=0;j<3;j++){if(e[j]==ult)continue;int M2=j<2?M|1<<e[j]:M,t2=t+(j==2);
    if(w[j]==ini){if(ult<0||e[j]<prim)continue;/* un solo sentido: 1.ª arista < última */}
    if(w[j]==ini){int B=0;for(int i=0;i<m;i++)if((vis>>i&1)&&(vis>>((i+1)%m)&1)&&!(M2>>i&1))B|=1<<i;cy.push_back({M2,t2,B});}
    else if(w[j]>ini&&!(vis>>w[j]&1))dfs(w[j],vis|1<<w[j],M2,t2,e[j],ult<0?e[j]:prim);}}
static const int MX=2048;struct Est{int n;Cy f[MX];};static Est pila[600];static int val[24];
static uint64_t*bitsT;static uint32_t*selloT,ep;                       // casillas (M, c<128): 2 palabras por M
static inline bool nueva(int M,int c){if((unsigned)c>=128u)muere("constante >= 128");if(selloT[M]!=ep){selloT[M]=ep;bitsT[2*M]=bitsT[2*M+1]=0;}uint64_t&w=bitsT[2*M+(c>>6)],b=1ull<<(c&63);if(w&b)return false;w|=b;return true;}
static inline void nuevaEp(){if(++ep==0){memset(selloT,0,sizeof(uint32_t)<<m);ep=1;}}
// ---- fase 2: libre = arcos sin fijar; lb = cotas inferiores; f.c = t + suma de arcos ya fijados
static uint64_t H[16384];static uint32_t He[16384],hep;static int op[2][4100];static bool hv[2][4100];
static int lb[24];
static void muestra(const char*q){if(todas){int n=0;printf("SOLUTION mates");for(int i=0;i<m;i++)printf(" %d",mate[i]);printf(" arcs");for(int i=0;i<m;i++){printf(" %d",lb[i]);n+=lb[i];}printf(" n=%d\n",n);}(void)q;sols++;hallada=true;}
static void cierra(const Est*E,int d,int F){ // F: arcos libres. Las formas de E ya no tienen arcos fijos en M y son todas válidas con los ceros fijados
  if(hallada&&!todas)return;
  struct Rest{int g[24];Rest(){memcpy(g,lb,sizeof g);}~Rest(){memcpy(lb,g,sizeof g);}}rest; // las cotas vuelven a su valor al salir
  for(;;){nod2++;int s=0;for(int i=0;i<m;i++)s+=lb[i];int se=max(s,N1);if(s>N2)return;int sf=0;for(int i=0;i<m;i++)if(!(F>>i&1))sf+=lb[i];
    int A=se-3;memset(op[0],0,sizeof(int)*(A+1));memset(op[1],0,sizeof(int)*(A+1));memset(hv[0],0,A+1);memset(hv[1],0,A+1);if(++hep==0){memset(He,0,sizeof He);hep=1;}int cl=0;
    for(int j=0;j<E->n;j++){const Cy&x=E->f[j];int l=x.c;for(int z=x.M;z;z&=z-1)l+=lb[__builtin_ctz(z)];int de=s-l;
      if(l>N2||de>N2-3)continue;if(!x.M&&l<3)continue;if(x.M==F&&de<0)continue;
      uint64_t key=(uint64_t)x.M<<16|(unsigned)x.c;uint32_t p=(uint32_t)((key*0x9E3779B97F4A7C15ull)>>50);bool ya=false;while(He[p]==hep){if(H[p]==key){ya=true;break;}p=(p+1)&16383;}if(ya)continue;He[p]=hep;H[p]=key;cl++;
      int a=l-3,b=de;if(x.M==F&&F)a=max(a,se-de-3);if(!x.M&&F)b=max(b,se-l);  // déficit fijo -> longitud >= se-de; longitud fija -> déficit >= se-l
      if(!x.M){if(a<=A)hv[0][a]=true;}if(a<=A)op[0][max(a,0)]++;
      if(x.M==F){if(b<=A)hv[1][b]=true;}if(b<=A)op[1][max(b,0)]++;}
    if(cl<se-2)return;
    if(!F){if(s<N1)return;for(int L=0;L<=s-3;L++)if(!hv[0][L])return;muestra("");return;}
    int lado=-1,obj=0,mej=1<<30;for(int g=0;g<2;g++){int ac=0;bool hueco=false;for(int x=0;x<=A;x++){ac+=op[g][x];if(ac<x+1)return;if(!hueco&&!hv[g][x]){hueco=true;if(ac-x<mej){mej=ac-x;lado=g;obj=x;}}}}
    // elección del arco (solo heurística): en el primer hueco con menos candidatas, el arco libre más repetido entre ellas
    int sc[24]={0},b=-1;if(lado>=0)for(int j=0;j<E->n;j++){const Cy&x=E->f[j];int Q=lado?F&~x.M:x.M;if(!Q)continue;int l=x.c;for(int z=x.M;z;z&=z-1)l+=lb[__builtin_ctz(z)];int c=lado?s-l:l-3;if(c>obj)continue;int p=c==obj?8:1;for(int z=Q;z;z&=z-1)sc[__builtin_ctz(z)]+=p;}
    for(int z=F;z;z&=z-1){int i=__builtin_ctz(z);if(b<0||sc[i]>sc[b])b=i;}
    // rama a_b = lb_b
    if(d+1>=600)muere("pila");Est*G=&pila[d+1];G->n=0;int bb=1<<b,v=lb[b];for(int j=0;j<E->n;j++){Cy x=E->f[j];if(!v&&(x.B&bb))continue;if(x.M&bb){x.M^=bb;x.c+=v;}G->f[G->n++]=x;}
    cierra(G,d+1,F&~bb);if(hallada&&!todas){return;}
    lb[b]++;}} // rama a_b >= lb_b+1
// ---- fase 1
static bool cerrar;static int fijados;static int peso[24]; // nº de ciclos que mueren si el arco vale 0: se reparte primero el mayor (solo orden)
static void testigo(int d,int pos,int L);
static void reparte(int d,int pos,int L,int R,int r){if(!R){if(!r)testigo(d,pos,L+1);return;}int i=-1;for(int z=R;z;z&=z-1){int j=__builtin_ctz(z);if(i<0||peso[j]>peso[i])i=j;}int b=1<<i,Q=R&~b,mn=__builtin_popcount(Q&pos);const Est&f=pila[d];if(d+1>=600)muere("pila");Est&g=pila[d+1];
  for(int v=(pos&b)?1:0;v+mn<=r;v++){if(!Q)v=r;nuevaEp();nod1++;int falta=N1-2,q=f.n;g.n=0;const Cy*p=f.f;Cy*o=g.f;int n=0;
    for(;q;q--,p++){if(!v&&(p->B&b)){if(n+q<=falta)break;continue;}Cy x=*p;if(x.M&b){x.M^=b;x.c+=v;}x.B&=~b;if((x.M||(x.c>=3&&x.c<=N2))&&nueva(x.M,x.c))n++;else if(n+q<=falta)break;*o++=x;}
    if(n>=falta){g.n=o-g.f;val[i]=v;fijados|=b;reparte(d+1,pos,L,Q,r-v);fijados&=~b;if(hallada&&!todas)return;}
    if(!Q)break;}}
static void testigo(int d,int pos,int L){if(hallada&&!todas)return;const Est&f=pila[d];if(L>U){hojas++;if(!cerrar)return;for(int i=0;i<m;i++)lb[i]=fijados>>i&1?val[i]:pos>>i&1;cierra(&pila[d],d,((1<<m)-1)&~fijados);return;}
  for(int j=0;j<f.n;j++){const Cy&x=f.f[j];if(!x.M&&x.c==L&&!(x.B&~pos)){testigo(d,pos,L+1);return;}}
  for(int a=0;a<f.n;a++){Cy x=f.f[a];int B=x.B&~pos;if(x.c+__builtin_popcount(x.M&pos)>L||(!x.M&&x.c!=L))continue;
    bool rep=false;for(int j=0;j<f.n&&!rep;j++)if(j!=a&&f.f[j].M==x.M&&f.f[j].c==x.c){int B2=f.f[j].B&~pos;if((B2&~B)==0&&(B2!=B||j<a))rep=true;}if(rep)continue;
    reparte(d,pos|x.B,L,x.M,L-x.c);if(hallada&&!todas)return;}}
int main(int ac,char**av){if(ac!=5){fprintf(stderr,"uso: cruce k n1 n2 U < diagramas\n");return 2;}k=atoi(av[1]);m=2*k;N1=atoi(av[2]);N2=atoi(av[3]);U=atoi(av[4]);todas=getenv("ALL");cerrar=!getenv("SIN_CIERRE");
  if(k<2||k>10||U<3||U>12||U>N1||N2<N1||N2>2050){fprintf(stderr,"limites\n");return 2;}
  bitsT=(uint64_t*)calloc(size_t(2)<<m,8);selloT=(uint32_t*)calloc(size_t(1)<<m,4);if(!bitsT||!selloT)return 3;
  string l;long D=0,rev=0,inc=0,cer=0,con=0,th=0,mx=0;uint64_t fnv=1469598103934665603ull;clock_t t0=clock();
  while(getline(cin,l)){for(char c:l){fnv^=(unsigned char)c;fnv*=1099511628211ull;}fnv^=10;fnv*=1099511628211ull;
    istringstream in(l);string sobra;int cc;for(int i=0;i<m;i++)if(!(in>>mate[i])||mate[i]<0||mate[i]>=m||mate[i]==i){fprintf(stderr,"linea %ld mal\n",D+1);return 2;}for(int i=0;i<m;i++)if(mate[mate[i]]!=i){fprintf(stderr,"linea %ld no es involucion\n",D+1);return 2;}if(!(in>>cc)||(in>>sobra)){fprintf(stderr,"linea %ld sin recuento o con sobras\n",D+1);return 2;}
    cy.clear();for(ini=0;ini<m;ini++)dfs(ini,1<<ini,0,0,-1,-1);if((int)cy.size()!=cc){fprintf(stderr,"linea %ld recuento %d, DFS %zu\n",D+1,cc,cy.size());return 2;}
    D++;if(cc<N1-2)continue;rev++;if(cc>MX)muere("MX");pila[0].n=cc;for(int i=0;i<cc;i++)pila[0].f[i]=cy[i];memset(peso,0,sizeof peso);for(auto&x:cy)for(int z=x.B;z;z&=z-1)peso[__builtin_ctz(z)]++;hojas=0;hallada=false;fijados=0;long a=nod1+nod2;testigo(0,0,3);mx=max(mx,nod1+nod2-a);
    if(hojas){inc++;th+=hojas;if(!cerrar)printf("INCONCLUSO %s\n",l.c_str());else if(hallada){con++;printf("CON_SOLUCION %s\n",l.c_str());}else cer++;}}
  if(cin.bad())return 2;
  printf("cruce k=%d n=%d..%d U=%d leidos %ld revisados %ld excluidos_directos %ld inconclusos %ld cerrados %ld con_solucion %ld abiertos %ld | ramas %ld nodos1 %ld nodos2 %ld max %ld | entrada_fnv64 %016llx cpu %.1f\n",k,N1,N2,U,D,rev,rev-inc,inc,cer,con,inc-cer-con,th,nod1,nod2,mx,(unsigned long long)fnv,double(clock()-t0)/CLOCKS_PER_SEC);
  return fflush(stdout)||ferror(stdout)?1:0;}
