// Erdős 1016, exclusión para todo n >= n1. Uso: ./excl_astra k n1 < lista
// ALL=1 enumera todas las soluciones del modelo de excl.cpp (incluidas las espurias).
// Reducción de palmentropyc/erdos-1016 @2f1ef0c. Ver podas.md.
#include <algorithm>
#include <array>
#include <bit>
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
using namespace std;

using Mask = unsigned;
using Word = uint64_t;
constexpr int K = 10, M = 2*K, C = 2 << K, V = C+K+4, W = C/64;
int k, m, n1, mate[M], a[M];
Mask full;
bool listAll;
long nodes, found;
// Contadores opcionales para distinguir las tres fases.
long zeroNodes, witnessNodes, fallbackCalls, fallbackNodes;
static inline int pop(Mask x) { return popcount(x); }
static inline int indexOf(Mask x) { return countr_zero(x); }
static inline Mask lowBit(Mask x) { return x & -x; }

struct Cycle { Mask S, bad; int t; };
Cycle cy[C], smallCycle[C];
int nc, ns, nw;
using Bits = array<Word,W>;
Bits invalid[M];
int cost[M];

// Cada conjunto no vacío de cuerdas induce dos conjuntos complementarios
// de arcos. Se recorren sus pares alternos desde el primer extremo.
static void forms() {
    Mask ends[1<<K], edges[1<<K], ep[K], path[K];
    ends[0]=edges[0]=0;
    int h=0;
    for (int i=0; i<m; ++i) if (mate[i]>i) {
        ep[h]=(1u<<i)|(1u<<mate[i]);
        path[h]=(1u<<mate[i])-(1u<<i);
        ++h;
    }
    nc=1; cy[0]={full,0,0};
    for (int r=1; r<(1<<k); ++r) {
        // La diferencia simétrica de los intervalos cambia de estado en E.
        int p=r&(r-1), q=indexOf(r);
        Mask E=ends[r]=ends[p]|ep[q], S=edges[r]=edges[p]^path[q];
        Mask adjacent=E&((E>>1)|((E&1)<<(m-1)));
        for(int w=0; w<2; ++w,S^=full) {
            int start=indexOf(E), v=start, count=0;
            do {
                ++count;
                int u=mate[v];
                if ((S>>u)&1) {
                    Mask right=E&~((2u<<u)-1);
                    v=right?indexOf(right):start;
                } else {
                    Mask left=E&((1u<<u)-1);
                    v=bit_width(left?left:E)-1;
                }
            } while(v!=start);
            if (count==pop(r)) cy[nc++]={S,adjacent&~S,count};
        }
    }
}

static void prepare() {
    nw=(nc+63)/64; ns=0;
    for(int i=0;i<m;i++) { fill_n(invalid[i].begin(),nw,0); cost[i]=0; }
    for(int j=0;j<nc;j++) {
        auto [S,B,t]=cy[j];
        for(Mask z=B;z;z&=z-1) {
            int i=indexOf(z); invalid[i][j>>6]|=Word(1)<<(j&63); cost[i]++;
        }
        if (t<=4) smallCycle[ns++]=cy[j];
    }
}

static void show(int n) {
    printf("SOLUTION mates");
    for(int i=0;i<m;i++) printf(" %d",mate[i]);
    printf(" arcs");
    for(int i=0;i<m;i++) printf(" %d",a[i]);
    printf(" n=%d\n",n);
    found++;
}

// Conocidos todos los ceros, cada longitud es l + suma_{i en R}(x_i),
// donde x_i = a_i real - a_i actual >= 0. Un solo registro por (R,l).
struct Form { Mask R; int l; };
Form pool[M+1][C];
constexpr int H=8192;
static uint32_t keys[H], stamp[H], epoch;
static inline void startTable() {
    if (++epoch==0) { fill_n(stamp,H,0u); epoch=1; }
}
// Comparación de la clave completa. El producto solo elige la primera casilla.
static inline bool insert(Mask R, int l) {
    uint32_t key=(R<<12)|unsigned(l);
    unsigned b=(key*2654435761u)>>(32-13);
    while(stamp[b]==epoch) {
        if(keys[b]==key) return false;
        b=(b+1)&(H-1);
    }
    stamp[b]=epoch; keys[b]=key;
    return true;
}

static bool lastArc(Mask F, int s, Form *fs, int cnt) {
    int i=indexOf(F);
    bool lengths[V]={}, deficits[V]={};
    for(int j=0;j<cnt;j++) {
        auto [R,l]=fs[j];
        if(!R) lengths[l]=true;
        else if(s>=l) deficits[s-l]=true;
    }
    for(int n=max(s,n1);n<=cnt+2;n++) {
        int x=3;
        while(x<=n && (lengths[x]||deficits[n-x])) ++x;
        if(x>n) {
            a[i]+=n-s; show(n); a[i]-=n-s;
            if(!listAll) return true;
        }
    }
    return false;
}

// Las entradas en hist incluyen las formas fijas (ya son distintas).
// Elegimos el primer hueco de cada lado y usamos el que tiene menos opciones.
static int hist[2][V];
static bool fixedAt[2][V];

static bool solve(Mask F, int s, Form *fs, int cnt) {
    // Al volver de esta rama también hay que restaurar los incrementos de a.
    struct Restore {
        int saved[M];
        Restore() { copy_n(a,m,saved); }
        ~Restore() { copy_n(saved,m,a); }
    } restore;
    const int dim=pop(F);
    for (;;) {
        nodes++; fallbackNodes++;
        const int se=max(n1,s), need=se-2;
        if(cnt<need || !F) return false;
        if(dim==1) return lastArc(F,s,fs,cnt);
        int limit=min(se-3,s+K);
        for(int side=0;side<2;side++) {
            fill_n(hist[side],limit+1,0); fill_n(fixedAt[side],limit+1,false);
        }
        for(int j=0;j<cnt;j++) {
            auto [R,l]=fs[j];
            int d=s-l;
            int x=max(0,(R==F?se-d:l)-3);
            int y=max(0,R?d:se-l);
            if(x<=limit) { ++hist[0][x]; if(!R) fixedAt[0][x]=true; }
            if(y<=limit) { ++hist[1][y]; if(R==F) fixedAt[1][y]=true; }
        }
        int side=-1, target=0, options=C+1;
        for(int g=0;g<2;g++) {
            int n=0; bool gap=false;
            for(int j=0;j<=limit;j++) {
                n+=hist[g][j];
                if(n<=j) return false;
                if(!gap && !fixedAt[g][j]) {
                    gap=true;
                    if(n-j<options) { options=n-j; side=g; target=j+(g?0:3); }
                }
            }
        }
        Mask fix=0; int inc=0; bool forced=false;
        if(side>=0) {
            int best=0;
            for(int j=0;j<cnt;j++) {
                auto [R,l]=fs[j];
                if(side) { R=F^R; l=s-l; }
                if(!R || l>target || (R==F && l+se-s>target)) continue;
                if(options==1 && (l==target || has_single_bit(R))) {
                    fix=R; inc=target-l; forced=true; break;
                }
                int score=64*(l==target)+pop(R);
                if(score>best) { best=score; fix=lowBit(R); }
            }
        }
        if(!fix) fix=lowBit(F);
        // Un único testigo con holgura nula, o con una sola incógnita,
        // determina todos sus arcos. En los demás casos se bifurca.
        int i=indexOf(fix);
        Mask G=F^fix;
        int nextS=s+inc, n=0;
        if(nextS>cnt+2) return false;
        a[i]+=inc;
        Form *next=pool[pop(G)];
        startTable();
        for(int j=0;j<cnt;j++) {
            auto [R,l]=fs[j];
            if((R>>i)&1) l+=inc;
            R&=G;
            if((R || l>=3) && (R!=G || l<=nextS) && insert(R,l)) next[n++]={R,l};
            if(n+(cnt-1-j)<max(n1,nextS)-2) break;
        }
        bool done=false;
        if(n>=max(n1,nextS)-2) {
            if(G) done=solve(G,nextS,next,n);
            else if(nextS>=n1) { show(nextS); done=!listAll; }
        }
        a[i]-=inc;
        if(done || forced) return done;
        ++a[i]; ++s;
        for(int j=0;j<cnt;j++) fs[j].l+=int((fs[j].R>>i)&1);
    }
}

// Antes del resolvedor general buscamos testigos simultáneos para 3,4,5,6.
// Es un filtro de existencia. Si pasa, solve empieza de nuevo en el mismo Z.
struct Tiny { Mask S; int base; };
static Tiny tiny[C], valid[C];
static int nt,nv;
static Mask positives;
static Word markers[1<<M];
static uint32_t version;
struct Fixed {
    // X son los arcos positivos fijados. Los tres planos de bits guardan
    // el exceso sobre 1 (como máximo 5), con el bit i para el arco i.
    Mask X,b1,b2,b4;
    inline int extra(Mask S) const {
        return pop(S&b1)+2*pop(S&b2)+4*pop(S&b4);
    }
    inline void add(Mask b) {
        b4^=b2&b1&b; b2^=b1&b; b1^=b;
    }
};
static bool enough(Fixed A) {
    if(++version==0) { fill_n(markers,1<<M,0); version=1; }
    // Una casilla por máscara libre. La mitad baja marca las constantes
    // encontradas (como máximo 3+4+5+6+k), la alta distingue las llamadas.
    Word tag=Word(version)<<32;
    int budget=nv-(n1-2);
    Mask F=positives&~A.X;
    for(int j=0;j<nv;j++) {
        auto [S,base]=valid[j];
        unsigned L=base-pop(S&F)+A.extra(S);
        Word b=Word(1)<<L;
        Word &slot=markers[S&F];
        if((slot>>32)!=version) slot=tag|b;
        else if(slot&b) { if(--budget<0) return false; }
        else slot|=b;
    }
    return true;
}
static bool witnesses(int x, Fixed A);
static bool distribute(int x, Fixed A, Mask free, int left) {
    if(left) {
        // Se distribuye una unidad cada vez, por índice no decreciente.
        for(;free;free&=free-1) {
            Fixed B=A; B.add(lowBit(free));
            if(distribute(x,B,free,left-1)) return true;
        }
        return false;
    }
    nodes++; witnessNodes++;
    if(x%2==0 && !enough(A)) return false;
    return x==6 || witnesses(x+1,A);
}
static bool witnesses(int x, Fixed A) {
    for(int j=0;j<nt;j++) {
        auto [S,base]=tiny[j];
        Mask free=S&~A.X;
        int left=x-base-A.extra(S);
        if(left<0 || (!free && left)) continue;
        Fixed B=A; B.X|=free;
        if(distribute(x,B,free,left)) return true;
        if(!free) return false; // Ya había un testigo fijo y falló sin añadir restricciones.
    }
    return false;
}
static bool possible(Mask Z) {
    positives=full^Z;
    nv=nt=0;
    for(int j=0;j<nc;j++) {
        auto [S,B,t]=cy[j];
        if(B&Z) continue;
        S&=positives;
        int base=t+pop(S);
        valid[nv++]={S,base};
        if(base<=6) tiny[nt++]={S,base};
    }
    return witnesses(3,{});
}

static bool positive(Mask Z) {
    Mask F=full^Z;
    int s=pop(F);
    if(!s) return false;
    bool three=false; int four=0;
    for(int j=0;j<ns;j++) {
        auto [S,B,t]=smallCycle[j];
        if(B&Z) continue;
        int l=t+pop(S&F);
        if(l<=3) three=true;
        if(l<=4) four++;
        if(three && four>=2) break;
    }
    if(!three || (n1>=4 && four<2)) return false;
    if(n1>=6 && !possible(Z)) return false;
    Form *fs=pool[s];
    startTable();
    int cnt=0;
    for(int j=0;j<nc;j++) {
        auto [S,B,t]=cy[j];
        if(B&Z) continue;
        Mask R=S&F;
        int l=t+pop(R);
        if((R || l>=3) && (R!=F || l<=s) && insert(R,l)) fs[cnt++]={R,l};
    }
    for(int i=0;i<m;i++) a[i]=(F>>i)&1;
    ++fallbackCalls;
    return solve(F,s,fs,cnt);
}

static bool zeros(Mask Z, int from, const Bits &dead, int budget) {
    nodes++; zeroNodes++;
    if(positive(Z)) return true;
    for(int i=from;i<m;i++) {
        if(cost[i]>nc-(n1-2)) continue;
        Bits more;
        int rest=budget;
        for(int j=0;j<nw && rest>=0;j++) {
            more[j]=dead[j]|invalid[i][j];
            rest-=popcount(invalid[i][j]&~dead[j]);
        }
        if(rest>=0 && zeros(Z|(1u<<i),i+1,more,rest)) return true;
    }
    return false;
}

static bool number(string_view arg,int &v) {
    auto [end,error]=from_chars(arg.data(),arg.data()+arg.size(),v);
    return error==errc{} && end==arg.data()+arg.size();
}

int main(int argc,char **argv) {
    if(argc!=3 || !number(argv[1],k) || k<2 || k>K || !number(argv[2],n1) || n1<3 || n1>C+2) {
        fprintf(stderr,"uso: excl_astra k n1  (2 <= k <= 10, 3 <= n1 <= 2050)\n");
        return 2;
    }
    m=2*k; full=(1u<<m)-1; listAll=getenv("ALL")!=nullptr;
    string line; long D=0,total=0,mx=0;
    clock_t start=clock();
    while(getline(cin,line)) {
        istringstream in(line);
        for(int i=0;i<m;i++)
            if(!(in>>mate[i]) || mate[i]<0 || mate[i]>=m || mate[i]==i) return 2;
        for(int i=0;i<m;i++) if(mate[mate[i]]!=i) return 2;
        ++D; forms();
        in>>ws;
        if(!in.eof()) {
            int expected;
            if(!(in>>expected) || expected!=nc || !(in>>ws).eof()) {
                fprintf(stderr,"diagrama %ld: recuento inválido, generados %d\n",D,nc);
                return 2;
            }
        }
        if(nc<n1-2) continue;
        nodes=0; prepare();
        zeros(0,0,Bits{},nc-(n1-2));
        total+=nodes; mx=max(mx,nodes);
    }
    if(!cin.eof()) return 2;
    double elapsed=double(clock()-start)/CLOCKS_PER_SEC;
    if(getenv("STATS")) fprintf(stderr,
        "zero_nodes %ld witness_nodes %ld fallback_calls %ld fallback_nodes %ld\n",
        zeroNodes,witnessNodes,fallbackCalls,fallbackNodes);
    printf("k=%d n=%d..0 diagrams %ld solutions %ld open 0 nodes %ld (largest %ld) time %.1f\n",k,n1,D,found,total,mx,elapsed);
    return fflush(stdout)||ferror(stdout)?1:0;
}
