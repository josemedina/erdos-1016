// Exclusión «para todo n >= n1» de C_n + k cuerdas pancíclico, por diagramas (método de palmentropyc, excl.cpp en
// github.com/palmentropyc/erdos-1016 @2f1ef0c), con podas adicionales cuya corrección está en podas.md.
// Las podas se propusieron en la revisión con Gemini 4 Neon; este código está escrito aparte.
// uso: excl_rapido k n1 < diagramas         ALL=1: lista todas las soluciones (para comparar con excl.cpp)
// Salida: una línea «k=.. n=n1..0 diagrams D solutions S open 0 nodes N (largest M) time T» (mismo formato que excl.cpp).
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

static int k, m, mate[32], N1;
static vector<int> fm, ft, fb;  // forma f: arcos usados, nº de cuerdas, arcos que no pueden valer 0
static long nodes;
static bool listAll;
static long found;

// Idéntica en efecto a forms() de excl.cpp: para cada subconjunto T de cuerdas y cada una de las dos alternancias de
// arcos, la forma es un ciclo del diagrama si al recorrerla se vuelve al inicio tras |T| cuerdas.
static void forms() {
  fm.assign(1, (1 << m) - 1); ft.assign(1, 0); fb.assign(1, 0);
  int id[32], q = 0;
  for (int i = 0; i < m; i++) if (mate[i] > i) id[i] = id[mate[i]] = q++;
  for (int T = 1; T < (1 << k); T++) {
    int p[32], c = 0, ix[32];
    for (int i = 0; i < m; i++) if (T >> id[i] & 1) { ix[i] = c; p[c++] = i; }
    for (int w = 0; w < 2; w++) {
      int j = 0, t = 0;
      do { t++; j = ix[mate[p[j]]]; j = ((j & 1) == w) ? j + 1 : j - 1; if (j == c) j = 0; if (j < 0) j = c - 1; } while (j);
      if (t != c / 2) continue;
      int M = 0, B = 0;
      for (int z = 0; z < c; z++) {
        int x = p[z], y = p[(z + 1) % c];
        if ((z & 1) == w) for (int u = x; u != y; u = (u + 1) % m) M |= 1 << u;
        else if ((x + 1) % m == y) B |= 1 << x;
      }
      fm.push_back(M); ft.push_back(t); fb.push_back(B);
    }
  }
}

struct St { int lb[32], ub[32]; };
enum { INFEAS = -1, SOLVED = -2 };
static const int MAXV = 4096;

static int sumMask(const int *lb, int S) { int r = 0; for (; S; S &= S - 1) r += lb[__builtin_ctz(S)]; return r; }

// Devuelve INFEAS, SOLVED o el arco por el que ramificar. Puede bajar ub[] (solo con las reglas de podas.md).
static int test(St &st) {
  const int C = fm.size(), full = (1 << m) - 1;
  static int have0[MAXV], open0[MAXV], have1[MAXV], open1[MAXV], excl[MAXV];
  static char seenL[MAXV], seenD[MAXV];
  static int L0[MAXV], L1[MAXV], LM[MAXV], DM[MAXV]; static char use[MAXV], f0[MAXV], f1[MAXV];
  for (;;) {
    int s = 0, Z = 0, F = 0;
    for (int i = 0; i < m; i++) {
      if (st.lb[i] > st.ub[i]) return INFEAS;
      s += st.lb[i];
      if (st.lb[i] == st.ub[i]) { if (!st.lb[i]) Z |= 1 << i; } else F |= 1 << i;
    }
    if (s > C + 2) return INFEAS;                                   // regla 0 (excl.cpp)
    if (!F) {                                                       // todo fijo: n = s, comprobar 3..n
      if (s < N1) return INFEAS;
      vector<char> g(s + 1, 0);
      for (int f = 0; f < C; f++) if (!(fb[f] & Z)) { int l = ft[f] + sumMask(st.lb, fm[f]); if (l <= s) g[l] = 1; }
      for (int L = 3; L <= s; L++) if (!g[L]) return INFEAS;
      return SOLVED;
    }
    const int se = max(s, N1);                                      // n >= se
    const int toL = N1, toD = N1 - 3;
    memset(have0, 0, sizeof(int) * (toL + 2)); memset(open0, 0, sizeof(int) * (toL + 2));
    memset(have1, 0, sizeof(int) * (toD + 2)); memset(open1, 0, sizeof(int) * (toD + 2));
    memset(excl, 0, sizeof(int) * (N1 + 2));
    memset(seenL, 0, se + 2); memset(seenD, 0, se + 2);
    int alive = 0;
    static int TA[1024], TB[1024];                                  // sumas de lb por bloques de 10 arcos
    for (int x = 1; x < 1024; x++) { int b = __builtin_ctz(x); TA[x] = TA[x & (x - 1)] + (b < m ? st.lb[b] : 0); TB[x] = TB[x & (x - 1)] + (b + 10 < m ? st.lb[b + 10] : 0); }
    for (int f = 0; f < C; f++) {
      use[f] = 0;
      if (fb[f] & Z) continue;                                      // no es ciclo (excl.cpp)
      int S = fm[f], Sc = full & ~S;
      int l0 = ft[f] + TA[S & 1023] + TB[S >> 10 & 1023], l1 = TA[Sc & 1023] + TB[Sc >> 10 & 1023] - ft[f];
      bool x0 = !(S & F), x1 = !(Sc & F);                           // longitud fija / déficit fijo
      int lm = x1 ? max(l0, se - l1) : l0;                          // regla A: longitud = n - déficit
      int dm = x0 ? max(l1, se - l0) : l1;                          // regla A: déficit = n - longitud
      L0[f] = l0; L1[f] = l1; LM[f] = lm; DM[f] = dm; f0[f] = x0; f1[f] = x1;
      if (x0 && l0 < 3) continue;                                   // regla B: no sirve para nada
      if (x1 && l1 < 0) continue;
      if (x0) { if (l0 <= se) { if (seenL[l0]) continue; seenL[l0] = 1; } }   // regla B: duplicados
      else if (x1) { if (l1 <= se) { if (seenD[l1]) continue; seenD[l1] = 1; } }
      use[f] = 1; alive++;
      if (x0) { if (l0 <= toL) have0[l0] = 1; } else if (lm <= toL) open0[max(lm, 3)]++;
      if (x1) { if (l1 <= toD) have1[l1] = 1; } else if (dm <= toD) open1[max(dm, 0)]++;
      int a = max(3, N1 - dm), b = min(N1 - 1, lm - 1);            // regla C
      if (a <= b) { excl[a]++; excl[b + 1]--; }
    }
    if (alive < se - 2) return INFEAS;                              // regla B': n - 2 formas distintas
    { int ex = 0; for (int L = 3; L <= N1 - 1; L++) { ex += excl[L]; if (alive - ex < N1 - 2) return INFEAS; } }
    int t0 = -1, t1 = -1, sp = 0;                                   // Hall por prefijos (excl.cpp) + primer prefijo justo
    for (int x = 3; x <= toL; x++) { sp += open0[x]; if (!have0[x]) { if (--sp < 0) return INFEAS; if (!sp && t0 < 0) t0 = x; } }
    sp = 0;
    for (int x = 0; x <= toD; x++) { sp += open1[x]; if (!have1[x]) { if (--sp < 0) return INFEAS; if (!sp && t1 < 0) t1 = x; } }
    bool changed = false;
    for (int f = 0; f < C; f++) {                                   // regla D (todas las formas válidas, también duplicadas)
      if (fb[f] & Z) continue;
      if (t0 >= 0 && !f0[f] && LM[f] <= t0)
        for (int z = fm[f] & F; z; z &= z - 1) { int i = __builtin_ctz(z), u = st.lb[i] + (t0 - L0[f]); if (u < st.ub[i]) { st.ub[i] = u; changed = true; } }
      if (t1 >= 0 && !f1[f] && DM[f] <= t1)
        for (int z = (full & ~fm[f]) & F; z; z &= z - 1) { int i = __builtin_ctz(z), u = st.lb[i] + (t1 - L1[f]); if (u < st.ub[i]) { st.ub[i] = u; changed = true; } }
    }
    for (int i = 0; i < m; i++) if (F >> i & 1) {                    // regla E
      int u = st.lb[i] + (alive + 2 - s); if (u < st.ub[i]) { st.ub[i] = u; changed = true; }
    }
    if (changed) continue;
    int sc[32] = {0}, b = -1;                                       // misma elección de arco que excl.cpp
    for (int f = 0; f < C; f++) if (ft[f] <= 5 || __builtin_popcount(fm[f]) <= 4) for (int z = fm[f] & F; z; z &= z - 1) sc[__builtin_ctz(z)]++;
    for (int i = 0; i < m; i++) if ((F >> i & 1) && (b < 0 || st.lb[i] < st.lb[b] || (st.lb[i] == st.lb[b] && sc[i] > sc[b]))) b = i;
    return b;
  }
}

static void show(const St &st) {
  int q = 0; printf("SOLUTION mates"); for (int i = 0; i < m; i++) printf(" %d", mate[i]);
  printf(" arcs"); for (int i = 0; i < m; i++) { printf(" %d", st.lb[i]); q += st.lb[i]; } printf(" n=%d\n", q);
}
static bool rec(St st) {
  nodes++;
  int b = test(st);
  if (b == INFEAS) return false;
  if (b == SOLVED) { if (listAll) { show(st); found++; return false; } return true; }
  St a = st; a.ub[b] = a.lb[b];                                     // rama 1: a_b = lb_b
  if (rec(a)) return true;
  st.lb[b]++;                                                       // rama 2: a_b > lb_b
  return rec(st);
}
int main(int ac, char **av) {
  k = atoi(av[1]); m = 2 * k; N1 = atoi(av[2]); listAll = getenv("ALL") != nullptr;
  if (k > 10 || m > 20 || N1 + 8 > MAXV) { fprintf(stderr, "límites\n"); return 2; }
  string l; long D = 0, total = 0, mx = 0;
  auto t0 = chrono::steady_clock::now();
  while (getline(cin, l)) {
    istringstream in(l); for (int i = 0; i < m; i++) in >> mate[i]; D++;
    forms();
    if ((int)fm.size() < N1 - 2) continue;
    if ((int)fm.size() + 8 > MAXV) { fprintf(stderr, "límites\n"); return 2; }
    St st; for (int i = 0; i < m; i++) { st.lb[i] = 0; st.ub[i] = (int)fm.size() + 2; }
    nodes = 0;
    St save = st;
    bool r = rec(st);
    total += nodes; mx = max(mx, nodes);
    if (r) { found++; printf("SOLUTION diagram"); for (int i = 0; i < m; i++) printf(" %d", mate[i]); printf("\n"); (void)save; }
  }
  double t = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
  printf("k=%d n=%d..0 diagrams %ld solutions %ld open 0 nodes %ld (largest %ld) time %.1f\n", k, N1, D, found, total, mx, t);
}
