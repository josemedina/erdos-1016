// Exclusión propia por ciclos cortos (validador). uso: corto k n1 U < diagramas
// Difiere de comprueba.cpp: NO enumera conjuntos de ceros. Para L=3..U elige un ciclo que dé L y fija sus arcos a valores >= 0
// (con los arcos de B del testigo marcados >= 1). Poda única: nº de funciones (arcos libres, constante) distintas >= n1-2.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <vector>
#include <chrono>
using namespace std;
struct Cy{int M,c,B;};typedef vector<Cy> VC;static int k,m,N1,U,mate[24],ini;static VC cy;static long nodos;
static void dfs(int v,int vis,int M,int t,int ult){int w[3]={(v+1)%m,(v+m-1)%m,mate[v]},e[3]={v,(v+m-1)%m,m+min(v,mate[v])};
  for(int j=0;j<3;j++){if(e[j]==ult)continue;int M2=j<2?M|1<<e[j]:M,t2=t+(j==2);
    if(w[j]==ini){if(ult<0)continue;int B=0;for(int i=0;i<m;i++)if((vis>>i&1)&&(vis>>((i+1)%m)&1)&&!(M2>>i&1))B|=1<<i;cy.push_back({M2,t2,B});}
    else if(w[j]>ini&&!(vis>>w[j]&1))dfs(w[j],vis|1<<w[j],M2,t2,e[j]);}}
static void ciclos(){VC r;for(ini=0;ini<m;ini++){cy.clear();dfs(ini,1<<ini,0,0,-1);for(auto&x:cy){bool d=false;for(auto&y:r)if(y.M==x.M&&y.c==x.c&&y.B==x.B){d=true;break;}if(!d)r.push_back(x);}}cy=r;}
static vector<uint64_t> tab;static vector<uint32_t> sello;static uint32_t ep;
static bool bastan(const VC&f){nodos++;int n=0,falta=N1-2;if((int)f.size()<falta)return false;ep++;for(auto&x:f){if(sello[x.M]!=ep){sello[x.M]=ep;tab[x.M]=0;}uint64_t b=1ull<<x.c;if(!(tab[x.M]&b)){tab[x.M]|=b;n++;}}return n>=falta;}
static bool testigo(const VC&f,int pos,int L);
// fija los arcos de R a valores >=0 (>=1 si están en pos) con suma exacta r
static bool reparte(const VC&f,int pos,int L,int R,int r){if(!R)return r==0&&testigo(f,pos,L+1);int i=__builtin_ctz(R),b=1<<i,Q=R&~b,mn=__builtin_popcount(Q&pos);
  for(int v=(pos&b)?1:0;v+mn<=r;v++){if(!Q)v=r;VC g;g.reserve(f.size());for(auto x:f){if(!v&&(x.B&b))continue;if(x.M&b){x.M^=b;x.c+=v;}x.B&=~b;g.push_back(x);}
    if(bastan(g)&&reparte(g,pos,L,Q,r-v))return true;if(!Q)break;}
  return false;}
static bool testigo(const VC&f,int pos,int L){if(L>U)return true;for(auto&x:f)if(!x.M&&x.c==L&&!(x.B&~pos))return testigo(f,pos,L+1);
  for(size_t a=0;a<f.size();a++){auto&x=f[a];int B=x.B&~pos;if(x.c+__builtin_popcount(x.M&pos)>L||(!x.M&&x.c!=L))continue;
    bool rep=false;for(size_t j=0;j<f.size()&&!rep;j++)if(j!=a&&f[j].M==x.M&&f[j].c==x.c){int B2=f[j].B&~pos;if((B2&~B)==0&&(B2!=B||j<a))rep=true;}if(rep)continue; // otro testigo igual con menos condiciones
    if(reparte(f,pos|x.B,L,x.M,L-x.c))return true;}
  return false;}
int main(int ac,char**av){k=atoi(av[1]);m=2*k;N1=atoi(av[2]);U=atoi(av[3]);if(k>9||U>10||U>N1)return 2;tab.resize(1<<m);sello.assign(1<<m,0);string l;long D=0,inc=0,mal=0,mx=0,tot=0;auto t0=chrono::steady_clock::now();
  while(getline(cin,l)){istringstream in(l);if(!(in>>mate[0]))continue;for(int i=1;i<m;i++)in>>mate[i];int cc;bool hay=(bool)(in>>cc);ciclos();D++;if(hay&&cc!=(int)cy.size())mal++;nodos=0;if((int)cy.size()>=N1-2&&bastan(cy)&&testigo(cy,0,3)){inc++;printf("INCONCLUSO %s\n",l.c_str());}tot+=nodos;mx=max(mx,nodos);}
  printf("corto k=%d n1=%d U=%d diagramas %ld inconclusos %ld recuento-mal %ld nodos %ld (max %ld) t %.1f\n",k,N1,U,D,inc,mal,tot,mx,chrono::duration<double>(chrono::steady_clock::now()-t0).count());}
