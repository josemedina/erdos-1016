// Comprobador independiente del censo (no comparte código con census.cpp de palmentropyc).
// Diagrama: 2k puntos en un círculo emparejados por k cuerdas; el multigrafo cúbico tiene las 2k aristas del círculo
// (punto i - punto i+1) y las k cuerdas. Su número de ciclos simples es el número de ciclos de C_n + cuerdas cuando
// todos los arcos son positivos y no hay extremos compartidos.
// Aquí: (1) se enumeran los emparejamientos y se queda el representante mínimo (orden lexicográfico del vector mate)
// de cada clase bajo rotaciones y reflexiones; (2) los ciclos simples se cuentan por DFS sobre aristas (no por subconjuntos
// de cuerdas como hace census.cpp).
// uso: censo_dfs k umbral > diagramas (mate canónico + ciclos) con al menos umbral ciclos; resumen en stderr
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
using namespace std;
static int k, m, mate[32], thr;
static long total = 0, classes = 0;
static map<int, long> hist;

// imagen de mate bajo x -> (s*x + r) mod m, s = +1 o -1
static void image(const int *a, int r, int s, int *b) {
  for (int x = 0; x < m; x++) {
    int y = ((s * x + r) % m + m) % m, z = ((s * a[x] + r) % m + m) % m;
    b[y] = z;
  }
}
static bool esMinimo() {
  int b[32];
  for (int s = -1; s <= 1; s += 2)
    for (int r = 0; r < m; r++) {
      if (s == 1 && r == 0) continue;
      image(mate, r, s, b);
      for (int x = 0; x < m; x++) {
        if (b[x] < mate[x]) return false;
        if (b[x] > mate[x]) break;
      }
    }
  return true;
}
// multigrafo: aristas 0..m-1 del círculo (x, x+1), aristas m.. de cuerdas
static int eu[64], ev[64], E;
static int adjE[32][3];
static bool usadoV[32];
static long cnt;
static int origen;
static void dfs(int v, int eprev) {
  for (int j = 0; j < 3; j++) {
    int e = adjE[v][j];
    if (e == eprev) continue;
    int w = eu[e] == v ? ev[e] : eu[e];
    if (w == origen) { cnt++; continue; }
    if (w < origen || usadoV[w]) continue;
    usadoV[w] = true;
    dfs(w, e);
    usadoV[w] = false;
  }
}
static long ciclos() {
  E = 0;
  int deg[32] = {0};
  for (int x = 0; x < m; x++) { eu[E] = x; ev[E] = (x + 1) % m; E++; }
  for (int x = 0; x < m; x++) if (mate[x] > x) { eu[E] = x; ev[E] = mate[x]; E++; }
  for (int e = 0; e < E; e++) { adjE[eu[e]][deg[eu[e]]++] = e; adjE[ev[e]][deg[ev[e]]++] = e; }
  cnt = 0;
  for (origen = 0; origen < m; origen++) { memset(usadoV, 0, sizeof usadoV); usadoV[origen] = true; dfs(origen, -1); }
  return cnt / 2;  // cada ciclo se recorre en los dos sentidos; incluye el propio círculo
}
static void rec(int i) {
  while (i < m && mate[i] >= 0) i++;
  if (i == m) {
    total++;
    if (!esMinimo()) return;
    classes++;
    long c = ciclos();
    hist[c]++;
    if (c >= thr) { for (int x = 0; x < m; x++) printf("%d ", mate[x]); printf("%ld\n", c); }
    return;
  }
  for (int j = i + 1; j < m; j++)
    if (mate[j] < 0) { mate[i] = j; mate[j] = i; rec(i + 1); mate[i] = mate[j] = -1; }
}
int main(int ac, char **av) {
  k = atoi(av[1]); thr = atoi(av[2]); m = 2 * k;
  memset(mate, -1, sizeof mate);
  rec(0);
  long a = 0;
  for (auto &x : hist) if (x.first >= thr) a += x.second;
  fprintf(stderr, "k=%d emparejamientos %ld clases %ld max %d; con al menos %d ciclos: %ld\n", k, total, classes,
          hist.rbegin()->first, thr, a);
}
