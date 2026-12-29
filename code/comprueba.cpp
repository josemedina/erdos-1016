// Comprobador independiente de la condición necesaria de testigos 3..6.
// c++ -std=c++17 -O3 comprueba.cpp -o comprueba
// ./comprueba k n1 [tope] < censo  (involución y recuento opcional).
// Extensión de Astra tras la revisión ciega: si se da un tope > 6, se registran
// las ramas que llegan a 6 y se repite en ellas con testigos hasta el tope.
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <vector>
using namespace std;

using Mask = unsigned;
struct Cycle { Mask arcs, forbidden; int chords; };
struct Form { Mask vars; int constant; };
using Forms = vector<Form>;

struct Check {
    int m, need, line=0, cap=6, target=6;
    vector<vector<pair<int,int>>> adj;
    vector<Cycle> cycles;
    vector<uint64_t> seen;

    Check(int k, int n) : m(2*k), need(n-2), adj(m), seen(1u<<m) {}
    void edge(int i, int j, int id) {
        adj[i].emplace_back(j,id);
        adj[j].emplace_back(i,id);
    }
    // Origen mínimo, primera arista con id menor que la última.
    // Los ciclos de dos aristas paralelas también cuentan.
    void path(int start, int u, int first, Mask visited, Mask arcs, int t) {
        for (auto [v,e] : adj[u]) {
            Mask a = arcs | (e < m ? 1u<<e : 0u);
            int c = t + (e >= m);
            if (v == start && e > first && first >= 0) {
                Mask forbidden = 0;
                for (int i=0; i<m; ++i)
                    if ((visited>>i & 1) && (visited>>((i+1)%m) & 1) && !(a>>i & 1))
                        forbidden |= 1u<<i;
                cycles.push_back({a,forbidden,c});
            } else if (v > start && !(visited>>v & 1))
                path(start,v,first<0 ? e : first,visited|(1u<<v),a,c);
        }
    }
    void diagram(const vector<int>& mate) {
        cycles.clear();
        for (auto& v : adj) v.clear();
        for (int i=0; i<m; ++i) {
            edge(i,(i+1)%m,i);
            if (i<mate[i]) edge(i,mate[i],m+i);
        }
        for (int i=0; i<m; ++i) path(i,i,-1,1u<<i,0,0);
    }
    // Una sola forma por par. La constante es <= k + 3 + 4 + ... + 10 <= 61,
    // porque cada testigo solo añade variables cuya suma no supera su longitud.
    bool enough(Forms& forms) {
        if (int(forms.size()) < need) return false;
        int n=0;
        for (auto f : forms) {
            uint64_t bit = uint64_t(1)<<f.constant;
            if (!(seen[f.vars] & bit)) {
                seen[f.vars] |= bit;
                forms[n++] = f;
            }
        }
        forms.resize(n);
        for (auto f : forms) seen[f.vars]=0;
        return n>=need;
    }
    bool witness(const Forms& forms, int length) {
        if (length>target) return true;
        for (auto f : forms)
            if (!f.vars && f.constant==length) return witness(forms,length+1);
        for (auto f : forms)
            if (f.vars && f.constant + __builtin_popcount(f.vars) <= length &&
                assign(forms,length,f.vars,length-f.constant)) return true;
        return false;
    }
    // Composiciones positivas. La sustitución puede fusionar formas, nunca separarlas.
    bool assign(const Forms& forms, int length, Mask vars, int sum) {
        if (!vars) return sum==0 && witness(forms,length+1);
        Mask bit = vars & -vars;
        Mask rest = vars ^ bit;
        int limit = sum - __builtin_popcount(rest);
        for (int x=rest ? 1 : sum; x<=limit; ++x) {
            Forms next = forms;
            for (auto& f : next) if (f.vars & bit) {
                f.vars ^= bit;
                f.constant += x;
            }
            if (enough(next) && assign(next,length,rest,sum-x)) return true;
        }
        return false;
    }
    // Los ceros se añaden en orden creciente. Conservar los ciclos originales
    // al ampliar Z, ya que cada representante puede tener prohibiciones distintas.
    bool possible(const vector<Cycle>& live, Mask zero=0, int from=0) {
        if (int(live.size()) < need) return false;
        Forms forms;
        forms.reserve(live.size());
        for (auto c : live) forms.push_back({c.arcs & ~zero,c.chords});
        if (!enough(forms)) return false;
        if (witness(forms,3)) {
            if (cap==6) return true;
            target=cap;
            bool maybe=witness(forms,3);
            target=6;
            cerr<<"linea "<<line<<" ceros "<<zero<<" supera6 "
                <<(maybe ? "inconcluso" : "excluido")<<" hasta "<<cap<<"\n";
            if (maybe) return true;
        }
        for (int i=from; i<m; ++i) {
            Mask bit = 1u<<i;
            vector<Cycle> child;
            child.reserve(live.size());
            for (auto c : live) if (!(c.forbidden & bit)) child.push_back(c);
            if (possible(child,zero|bit,i+1)) return true;
        }
        return false;
    }
};

int main(int argc, char** argv) {
    int k,n,cap=6;
    if ((argc!=3 && argc!=4) || (argc==4 && !(istringstream(argv[3])>>cap)) || !(istringstream(argv[1])>>k) || !(istringstream(argv[2])>>n)
            || k<1 || k>9 || n<6 || cap<6 || cap>min(n,10)) {
        cerr<<"Uso: comprueba k n1 [tope]    (1 <= k <= 9, 6 <= tope <= min(n1,10))\n";
        return 2;
    }
    Check check(k,n);
    check.cap=cap;
    int line=0, open=0;
    string s;
    while (getline(cin,s)) {
        ++line;
        istringstream in(s);
        vector<int> mate(2*k,-1);
        for (int& v : mate) in>>v;
        bool valid=bool(in);
        for (int i=0; i<2*k; ++i)
            valid &= mate[i]>=0 && mate[i]<2*k && mate[i]!=i && mate[mate[i]]==i;
        if (!valid) { cerr<<"Diagrama inválido en línea "<<line<<"\n"; return 2; }
        check.diagram(mate);
        in>>ws;
        if (!in.eof()) {
            int count;
            if (!(in>>count) || count!=int(check.cycles.size()) || !(in>>ws).eof()) {
                cerr<<"Recuento inválido en línea "<<line<<", DFS="<<check.cycles.size()<<"\n";
                return 2;
            }
        }
        check.line=line;
        bool maybe=check.possible(check.cycles);
        open+=maybe;
        cout<<line<<(maybe ? " inconcluso\n" : " excluido\n");
    }
    cerr<<"diagramas "<<line<<" excluidos "<<line-open<<" inconclusos "<<open<<"\n";
    return cin.bad() || !cout ? 2 : 0;
}
