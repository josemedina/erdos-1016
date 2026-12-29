// Erdős 1016, exclusión en banda n1 <= n <= n2 (o n >= n1 si n2 == 0) para C_n + k cuerdas.
// Base: carrera/astra/excl_astra.cpp (reducción de palmentropyc/erdos-1016 @2f1ef0c).
// Mejoras híbridas (producción):
//   - Testigos cortos seguros hasta WMAX <= 14: máscaras de 128 bits (unsigned __int128)
//     y 4 planos de bits (exceso 0..15), con comprobación explícita de no desbordamiento.
//   - Poda de subárbol enough(Z) en zeros() y deduplicación previa de valid[] y tiny[].
//   - Banda superior explícita n2 (argumento obligatorio: 0 = sin tope, >= n1 = banda [n1, n2]).
//   - Validación estricta de entrada (líneas mal formadas/truncadas, recuento, emparejamientos
//     repetidos), SHA-256 de la entrada cruda en stdin y comprobación de errores de escritura.
//
// Uso: ./excl_hibrido k n1 n2 [wmax] < diagramas
//   ALL=1   : lista todas las soluciones del modelo de excl.cpp (incluidas espurias).
//   STATS=1 : imprime contadores de fases en stderr.
#include <algorithm>
#include <array>
#include <bit>
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>
using namespace std;

using Mask = unsigned;
using Word = uint64_t;
using U128 = unsigned __int128;

constexpr int K = 10, M = 2 * K, C = 2 << K, V = C + K + 4, W = C / 64;
constexpr int MAX_WMAX = 14;

int k, m, n1, n2, wmax = 12, mate[M], a[M];
Mask full;
bool listAll, writeError;
long nodes, found;
long zeroNodes, witnessNodes, fallbackCalls, fallbackNodes;

static inline int pop(Mask x) { return popcount(x); }
static inline int indexOf(Mask x) { return countr_zero(x); }
static inline Mask lowBit(Mask x) { return x & -x; }
static inline int capN(int cnt) { return n2 > 0 ? min(cnt + 2, n2) : (cnt + 2); }

[[noreturn]] static void dieInternal(const char *msg, long val) {
    fprintf(stderr, "ERROR interno (%s: %ld)\n", msg, val);
    abort();
}

// --- SHA-256 estándar (FIPS 180-4) sobre los bytes crudos de stdin ---
struct Sha256 {
    uint32_t h[8] = {
        0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au,
        0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u
    };
    uint8_t buf[64] = {};
    size_t len = 0;
    uint64_t totalBits = 0;

    static inline uint32_t rotr(uint32_t x, unsigned r) { return (x >> r) | (x << (32u - r)); }

    void compress(const uint8_t blk[64]) {
        static constexpr uint32_t rk[64] = {
            0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, 0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
            0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u, 0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
            0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu, 0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
            0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u, 0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
            0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u, 0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
            0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u, 0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
            0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u, 0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
            0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u, 0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u
        };
        uint32_t w[64];
        for (int i = 0; i < 16; ++i) {
            w[i] = (uint32_t(blk[4 * i]) << 24) | (uint32_t(blk[4 * i + 1]) << 16) |
                   (uint32_t(blk[4 * i + 2]) << 8) | uint32_t(blk[4 * i + 3]);
        }
        for (int i = 16; i < 64; ++i) {
            uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
            uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        uint32_t a0 = h[0], b0 = h[1], c0 = h[2], d0 = h[3];
        uint32_t e0 = h[4], f0 = h[5], g0 = h[6], h0 = h[7];
        for (int i = 0; i < 64; ++i) {
            uint32_t S1 = rotr(e0, 6) ^ rotr(e0, 11) ^ rotr(e0, 25);
            uint32_t ch = (e0 & f0) ^ (~e0 & g0);
            uint32_t t1 = h0 + S1 + ch + rk[i] + w[i];
            uint32_t S0 = rotr(a0, 2) ^ rotr(a0, 13) ^ rotr(a0, 22);
            uint32_t maj = (a0 & b0) ^ (a0 & c0) ^ (b0 & c0);
            uint32_t t2 = S0 + maj;
            h0 = g0; g0 = f0; f0 = e0; e0 = d0 + t1;
            d0 = c0; c0 = b0; b0 = a0; a0 = t1 + t2;
        }
        h[0] += a0; h[1] += b0; h[2] += c0; h[3] += d0;
        h[4] += e0; h[5] += f0; h[6] += g0; h[7] += h0;
    }

    void update(const uint8_t *data, size_t n) {
        totalBits += uint64_t(n) * 8u;
        size_t i = 0;
        if (len > 0) {
            size_t take = min(n, 64 - len);
            memcpy(buf + len, data, take);
            len += take; i += take;
            if (len == 64) { compress(buf); len = 0; }
        }
        while (i + 64 <= n) { compress(data + i); i += 64; }
        if (i < n) { len = n - i; memcpy(buf, data + i, len); }
    }

    void finishHex(char out[65]) {
        buf[len++] = 0x80u;
        if (len > 56) {
            memset(buf + len, 0, 64 - len);
            compress(buf);
            len = 0;
        }
        memset(buf + len, 0, 56 - len);
        for (int i = 0; i < 8; ++i) buf[56 + i] = uint8_t(totalBits >> (56 - 8 * i));
        compress(buf);
        static constexpr char hex[] = "0123456789abcdef";
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) out[8 * i + j] = hex[(h[i] >> (28 - 4 * j)) & 0xfu];
        }
        out[64] = '\0';
    }
};

// --- Detección exacta de emparejamientos repetidos ---
struct MateKey {
    uint8_t v[M] = {};
    bool operator==(const MateKey &o) const { return memcmp(v, o.v, M) == 0; }
};
struct MateKeyHash {
    size_t operator()(const MateKey &x) const noexcept {
        uint64_t a0 = 0, a1 = 0, a2 = 0;
        memcpy(&a0, x.v, 8);
        memcpy(&a1, x.v + 8, 8);
        memcpy(&a2, x.v + 16, 4);
        uint64_t h = a0 * 0x9e3779b97f4a7c15ULL ^ (a1 + 0xbf58476d1ce4e5b9ULL);
        h = (h ^ (h >> 30)) * 0xbf58476d1ce4e5b9ULL ^ a2;
        h = (h ^ (h >> 27)) * 0x94d049bb133111ebULL;
        return size_t(h ^ (h >> 31));
    }
};

struct Cycle { Mask S, bad; int t; };
Cycle cy[C];
int nc, nw;
using Bits = array<Word, W>;
Bits invalid[M];
int cost[M];

// Generación exacta de ciclos del diagrama (idéntica a excl.cpp y excl_astra.cpp).
static void forms() {
    Mask ends[1 << K], edges[1 << K], ep[K], path[K];
    ends[0] = edges[0] = 0;
    int h = 0;
    for (int i = 0; i < m; ++i) if (mate[i] > i) {
        ep[h] = (1u << i) | (1u << mate[i]);
        path[h] = (1u << mate[i]) - (1u << i);
        ++h;
    }
    nc = 1; cy[0] = {full, 0, 0};
    for (int r = 1; r < (1 << k); ++r) {
        int p = r & (r - 1), q = indexOf(r);
        Mask E = ends[r] = ends[p] | ep[q], S = edges[r] = edges[p] ^ path[q];
        Mask adjacent = E & ((E >> 1) | ((E & 1) << (m - 1)));
        for (int w = 0; w < 2; ++w, S ^= full) {
            int start = indexOf(E), v = start, count = 0;
            do {
                ++count;
                int u = mate[v];
                if ((S >> u) & 1) {
                    Mask right = E & ~((2u << u) - 1);
                    v = right ? indexOf(right) : start;
                } else {
                    Mask left = E & ((1u << u) - 1);
                    v = bit_width(left ? left : E) - 1;
                }
            } while (v != start);
            if (count == pop(r)) {
                if (nc >= C) dieInternal("nc >= C", nc);
                cy[nc++] = {S, adjacent & ~S, count};
            }
        }
    }
}

static void prepare() {
    nw = (nc + 63) / 64;
    if (nw > W) dieInternal("nw > W", nw);
    for (int i = 0; i < m; i++) { fill_n(invalid[i].begin(), nw, 0); cost[i] = 0; }
    for (int j = 0; j < nc; j++) {
        auto [S, B, t] = cy[j];
        for (Mask z = B; z; z &= z - 1) {
            int i = indexOf(z);
            invalid[i][j >> 6] |= Word(1) << (j & 63);
            cost[i]++;
        }
    }
}

static void show(int n) {
    if (printf("SOLUTION mates") < 0) { writeError = true; return; }
    for (int i = 0; i < m; i++) if (printf(" %d", mate[i]) < 0) { writeError = true; return; }
    if (printf(" arcs") < 0) { writeError = true; return; }
    for (int i = 0; i < m; i++) if (printf(" %d", a[i]) < 0) { writeError = true; return; }
    if (printf(" n=%d\n", n) < 0) { writeError = true; return; }
    found++;
}

// --- Resolvedor general (exacto con banda n <= n2) ---
struct Form { Mask R; int l; };
Form pool[M + 1][C];
constexpr int H = 8192;
static uint32_t keys[H], stamp[H], epoch;

static inline void startTable() {
    if (++epoch == 0) { fill_n(stamp, H, 0u); epoch = 1; }
}

static inline bool insert(Mask R, int l) {
    if (R >= (1u << M) || static_cast<unsigned>(l) >= 4096u) dieInternal("clave insert", l);
    uint32_t key = (R << 12) | static_cast<unsigned>(l);
    unsigned b = (key * 2654435761u) >> (32 - 13);
    while (stamp[b] == epoch) {
        if (keys[b] == key) return false;
        b = (b + 1) & (H - 1);
    }
    stamp[b] = epoch; keys[b] = key;
    return true;
}

static bool lastArc(Mask F, int s, Form *fs, int cnt) {
    int i = indexOf(F);
    bool lengths[V] = {}, deficits[V] = {};
    for (int j = 0; j < cnt; j++) {
        auto [R, l] = fs[j];
        if (!R) {
            if (static_cast<unsigned>(l) >= static_cast<unsigned>(V)) dieInternal("lastArc l", l);
            lengths[l] = true;
        } else if (s >= l) {
            if (static_cast<unsigned>(s - l) >= static_cast<unsigned>(V)) dieInternal("lastArc d", s - l);
            deficits[s - l] = true;
        }
    }
    const int nmax = capN(cnt);
    for (int n = max(s, n1); n <= nmax; n++) {
        int x = 3;
        while (x <= n && (lengths[x] || deficits[n - x])) ++x;
        if (x > n) {
            a[i] += n - s; show(n); a[i] -= n - s;
            if (writeError || !listAll) return true;
        }
    }
    return false;
}

static int hist[2][V];
static bool fixedAt[2][V];

static bool solve(Mask F, int s, Form *fs, int cnt) {
    struct Restore {
        int saved[M];
        Restore() { copy_n(a, m, saved); }
        ~Restore() { copy_n(saved, m, a); }
    } restore;
    const int dim = pop(F);
    for (;;) {
        if (writeError) return true;
        nodes++; fallbackNodes++;
        const int nmax = capN(cnt);
        const int se = max(n1, s), need = se - 2;
        if (cnt < need || se > nmax || !F) return false;
        if (dim == 1) return lastArc(F, s, fs, cnt);
        int limit = min(se - 3, s + K);
        if (limit >= V) dieInternal("limit >= V", limit);
        for (int side = 0; side < 2; side++) {
            fill_n(hist[side], limit + 1, 0);
            fill_n(fixedAt[side], limit + 1, false);
        }
        for (int j = 0; j < cnt; j++) {
            auto [R, l] = fs[j];
            int d = s - l;
            int x = max(0, (R == F ? se - d : l) - 3);
            int y = max(0, R ? d : se - l);
            if (x <= limit) { ++hist[0][x]; if (!R) fixedAt[0][x] = true; }
            if (y <= limit) { ++hist[1][y]; if (R == F) fixedAt[1][y] = true; }
        }
        int side = -1, target = 0, options = C + 1;
        for (int g = 0; g < 2; g++) {
            int n = 0; bool gap = false;
            for (int j = 0; j <= limit; j++) {
                n += hist[g][j];
                if (n <= j) return false;
                if (!gap && !fixedAt[g][j]) {
                    gap = true;
                    if (n - j < options) { options = n - j; side = g; target = j + (g ? 0 : 3); }
                }
            }
        }
        Mask fix = 0; int inc = 0; bool forced = false;
        if (side >= 0) {
            int best = 0;
            for (int j = 0; j < cnt; j++) {
                auto [R, l] = fs[j];
                if (side) { R = F ^ R; l = s - l; }
                if (!R || l > target || (R == F && l + se - s > target)) continue;
                if (options == 1 && (l == target || has_single_bit(R))) {
                    fix = R; inc = target - l; forced = true; break;
                }
                int score = 64 * (l == target) + pop(R);
                if (score > best) { best = score; fix = lowBit(R); }
            }
        }
        if (!fix) fix = lowBit(F);
        int i = indexOf(fix);
        Mask G = F ^ fix;
        int nextS = s + inc, n = 0;
        if (nextS > nmax) return false;
        a[i] += inc;
        Form *next = pool[pop(G)];
        startTable();
        for (int j = 0; j < cnt; j++) {
            auto [R, l] = fs[j];
            if ((R >> i) & 1) l += inc;
            R &= G;
            if ((R || (l >= 3 && l <= nmax)) &&
                (R != G || (l <= nextS && nextS - l <= nmax - 3)) &&
                insert(R, l)) {
                next[n++] = {R, l};
            }
            if (n + (cnt - 1 - j) < max(n1, nextS) - 2) break;
        }
        bool done = false;
        if (n >= max(n1, nextS) - 2) {
            if (G) done = solve(G, nextS, next, n);
            else if (nextS >= n1 && nextS <= nmax) { show(nextS); done = writeError || !listAll; }
        }
        a[i] -= inc;
        if (done || forced) return done;
        ++a[i]; ++s;
        for (int j = 0; j < cnt; j++) fs[j].l += int((fs[j].R >> i) & 1);
    }
}

// --- Filtro seguro de testigos cortos (3..wmax, máscaras 128 bits, 4 planos de bits) ---
struct Tiny { Mask S; int base; };
static Tiny tiny[C], valid[C];
static int nt, nv, effWmax;
static Mask positives;
static vector<U128> seenMask;
static vector<uint32_t> seenVer;
static uint32_t verEpoch = 0;

static inline void nextVer() {
    if (++verEpoch == 0) { fill(seenVer.begin(), seenVer.end(), 0u); verEpoch = 1; }
}

// 4 planos de bits: exceso sobre 1 en [0..15] (soporta a_i <= 16, suficiente para WMAX <= 14).
struct Fixed {
    Mask X, b1, b2, b4, b8;
    inline int extra(Mask S) const {
        return pop(S & b1) + 2 * pop(S & b2) + 4 * pop(S & b4) + 8 * pop(S & b8);
    }
    inline void add(Mask b) {
        Mask c1 = b1 & b; b1 ^= b;
        Mask c2 = b2 & c1; b2 ^= c1;
        Mask c3 = b4 & c2; b4 ^= c2;
        if (b8 & c3) dieInternal("desbordamiento b1..b8", int(indexOf(b)));
        b8 ^= c3;
    }
};

// Para k <= 10 y WMAX <= 14, la suma de arcos fijados es <= sum_{3..14}(x-1) = 90,
// luego L <= 90 + 10 = 100 < 128. Se verifica explícitamente L < 128 sin truncado silencioso.
static bool enough(const Fixed &A) {
    nextVer();
    int budget = nv - (n1 - 2);
    Mask F = positives & ~A.X;
    for (int j = 0; j < nv; j++) {
        auto [S, base] = valid[j];
        Mask R = S & F;
        int Li = base - pop(R) + A.extra(S);
        if (Li < 0 || Li >= 128) dieInternal("constante L fuera de [0,127]", Li);
        unsigned L = static_cast<unsigned>(Li);
        if (R == 0 && (L < 3u || (n2 > 0 && L > static_cast<unsigned>(n2)))) {
            if (--budget < 0) return false;
            continue;
        }
        U128 b = U128(1) << L;
        if (seenVer[R] != verEpoch) { seenVer[R] = verEpoch; seenMask[R] = b; }
        else if (seenMask[R] & b) { if (--budget < 0) return false; }
        else seenMask[R] |= b;
    }
    return true;
}

static bool witnesses(int x, const Fixed &A);

static bool distribute(int x, const Fixed &A, Mask freeMask, int left) {
    if (left) {
        for (; freeMask; freeMask &= freeMask - 1) {
            Fixed B = A; B.add(lowBit(freeMask));
            if (distribute(x, B, freeMask, left - 1)) return true;
        }
        return false;
    }
    nodes++; witnessNodes++;
    if ((x == 4 || x >= 6) && !enough(A)) return false;
    return x == effWmax || witnesses(x + 1, A);
}

static bool witnesses(int x, const Fixed &A) {
    for (int j = 0; j < nt; j++) {
        auto [S, base] = tiny[j];
        if ((S & ~A.X) == 0 && base + A.extra(S) == x) return distribute(x, A, 0, 0);
    }
    for (int j = 0; j < nt; j++) {
        auto [S, base] = tiny[j];
        Mask freeMask = S & ~A.X;
        if (!freeMask) continue;
        int left = x - base - A.extra(S);
        if (left < 0) continue;
        if (left > 15) dieInternal("left > 15 en witnesses", left);
        Fixed B = A; B.X |= freeMask;
        if (distribute(x, B, freeMask, left)) return true;
    }
    return false;
}

// Deduplica formas vivas bajo Z por (S & F, t). Si quedan < n1 - 2 clases útiles,
// subOk = false poda todo el subárbol de ampliaciones Z' >= Z (mismo lema que comprueba.cpp).
static bool positive(Mask Z, bool &subOk) {
    Mask F = full ^ Z;
    int s = pop(F);
    positives = F;
    nextVer();
    nv = nt = 0;
    bool three = false; int four = 0;
    effWmax = (wmax >= 6 && n1 >= 6) ? min(wmax, n1) : 0;
    for (int j = 0; j < nc; j++) {
        auto [S, B, t] = cy[j];
        if (B & Z) continue;
        S &= F;
        if (S == 0 && (t < 3 || (n2 > 0 && t > n2))) continue;
        U128 b = U128(1) << static_cast<unsigned>(t);
        if (seenVer[S] == verEpoch && (seenMask[S] & b)) continue;
        if (seenVer[S] != verEpoch) { seenVer[S] = verEpoch; seenMask[S] = b; }
        else seenMask[S] |= b;
        int base = t + pop(S);
        valid[nv++] = {S, base};
        if (base <= 3) three = true;
        if (base <= 4) four++;
        if (effWmax && base <= effWmax) tiny[nt++] = {S, base};
    }
    if (nv < n1 - 2) { subOk = false; return false; }
    subOk = true;
    if (!s || !three || (n1 >= 4 && four < 2)) return false;
    if (effWmax >= 6 && !witnesses(3, {})) return false;

    const int nmax = capN(nv);
    if (s > nmax) return false;
    Form *fs = pool[s];
    startTable();
    int cnt = 0;
    for (int j = 0; j < nv; j++) {
        auto [R, l] = valid[j];
        if ((R || (l >= 3 && l <= nmax)) &&
            (R != F || (l <= s && s - l <= nmax - 3)) &&
            insert(R, l)) {
            fs[cnt++] = {R, l};
        }
    }
    for (int i = 0; i < m; i++) a[i] = (F >> i) & 1;
    ++fallbackCalls;
    return solve(F, s, fs, cnt);
}

static bool zeros(Mask Z, int from, const Bits &dead, int budget) {
    if (writeError) return true;
    nodes++; zeroNodes++;
    bool subOk = true;
    if (positive(Z, subOk)) return true;
    if (!subOk) return false;
    const int maxDead = nc - (n1 - 2);
    for (int i = from; i < m; i++) {
        if (cost[i] > maxDead) continue;
        Bits more;
        int rest = budget;
        for (int j = 0; j < nw && rest >= 0; j++) {
            more[j] = dead[j] | invalid[i][j];
            rest -= popcount(invalid[i][j] & ~dead[j]);
        }
        if (rest >= 0 && zeros(Z | (1u << i), i + 1, more, rest)) return true;
    }
    return false;
}

static bool parseStrictInt(string_view s, int &v) {
    if (s.empty() || s[0] < '0' || s[0] > '9') return false;
    auto [end, ec] = from_chars(s.data(), s.data() + s.size(), v);
    return ec == errc{} && end == s.data() + s.size();
}

static bool parseLine(string_view line, long lineNo, bool &hasExpected, int &expected) {
    size_t pos = 0, len = line.size();
    auto nextTok = [&](string_view &tok) -> bool {
        while (pos < len && (line[pos] == ' ' || line[pos] == '\t' || line[pos] == '\r')) ++pos;
        if (pos >= len) return false;
        size_t start = pos;
        while (pos < len && line[pos] != ' ' && line[pos] != '\t' && line[pos] != '\r') ++pos;
        tok = line.substr(start, pos - start);
        return true;
    };
    string_view tok;
    for (int i = 0; i < m; ++i) {
        if (!nextTok(tok) || !parseStrictInt(tok, mate[i]) || mate[i] < 0 || mate[i] >= m || mate[i] == i) {
            fprintf(stderr, "linea %ld: emparejamiento mal formado o truncado\n", lineNo);
            return false;
        }
    }
    for (int i = 0; i < m; ++i) {
        if (mate[mate[i]] != i) {
            fprintf(stderr, "linea %ld: no es una involución\n", lineNo);
            return false;
        }
    }
    hasExpected = false; expected = 0;
    if (nextTok(tok)) {
        if (!parseStrictInt(tok, expected) || expected < 1 || expected > C) {
            fprintf(stderr, "linea %ld: recuento de ciclos mal formado\n", lineNo);
            return false;
        }
        hasExpected = true;
        if (nextTok(tok)) {
            fprintf(stderr, "linea %ld: tokens sobrantes\n", lineNo);
            return false;
        }
    }
    return true;
}

int main(int argc, char **argv) {
    if ((argc != 4 && argc != 5) ||
        !parseStrictInt(argv[1], k) || k < 2 || k > K ||
        !parseStrictInt(argv[2], n1) || n1 < 3 || n1 > C + 2 ||
        !parseStrictInt(argv[3], n2) || (n2 != 0 && (n2 < n1 || n2 > C + 2))) {
        fprintf(stderr,
                "uso: %s k n1 n2 [wmax] < diagramas\n"
                "  2 <= k <= %d, 3 <= n1 <= %d, n2 == 0 (sin tope) o n1 <= n2 <= %d\n"
                "  wmax: 0 (sin testigos) o 6 <= wmax <= %d (por defecto 12)\n",
                argv[0], K, C + 2, C + 2, MAX_WMAX);
        return 2;
    }
    if (argc == 5) {
        if (!parseStrictInt(argv[4], wmax) || (wmax != 0 && (wmax < 6 || wmax > MAX_WMAX))) {
            fprintf(stderr, "wmax inválido (0 o 6..%d)\n", MAX_WMAX);
            return 2;
        }
    }
    m = 2 * k;
    full = (1u << m) - 1;
    listAll = getenv("ALL") != nullptr;
    seenMask.assign(size_t(1) << m, 0);
    seenVer.assign(size_t(1) << m, 0u);

    struct InputRow {
        array<uint8_t, M> mvec = {};
        int expected = 0;
        bool hasExpected = false;
    };

    Sha256 sha;
    vector<InputRow> rows;
    {
        unordered_set<MateKey, MateKeyHash> seenMates;
        long lineNo = 0;
        auto ingestLine = [&](string_view line) -> bool {
            ++lineNo;
            bool hasExpected = false;
            int expected = 0;
            if (!parseLine(line, lineNo, hasExpected, expected)) return false;
            MateKey mk;
            InputRow row;
            for (int i = 0; i < m; ++i) {
                mk.v[i] = uint8_t(mate[i]);
                row.mvec[i] = uint8_t(mate[i]);
            }
            if (!seenMates.insert(mk).second) {
                fprintf(stderr, "linea %ld: emparejamiento repetido\n", lineNo);
                return false;
            }
            row.expected = expected;
            row.hasExpected = hasExpected;
            rows.push_back(row);
            return true;
        };

        // Lectura cruda por bloques para validar toda la entrada y calcular SHA-256 exacto de stdin.
        constexpr size_t BUFSZ = 1 << 16;
        vector<uint8_t> rbuf(BUFSZ);
        string curLine;
        while (true) {
            size_t got = fread(rbuf.data(), 1, BUFSZ, stdin);
            if (got > 0) {
                sha.update(rbuf.data(), got);
                if (memchr(rbuf.data(), '\0', got) != nullptr) {
                    fprintf(stderr, "entrada contiene byte nulo\n");
                    return 2;
                }
                const char *p = reinterpret_cast<const char *>(rbuf.data());
                size_t off = 0;
                while (off < got) {
                    const void *nl = memchr(p + off, '\n', got - off);
                    if (!nl) {
                        curLine.append(p + off, got - off);
                        break;
                    }
                    size_t nlPos = static_cast<const char *>(nl) - p;
                    curLine.append(p + off, nlPos - off);
                    if (!ingestLine(curLine)) return 2;
                    curLine.clear();
                    off = nlPos + 1;
                }
            }
            if (got < BUFSZ) {
                if (ferror(stdin)) {
                    fprintf(stderr, "error de lectura en stdin\n");
                    return 2;
                }
                break;
            }
        }
        if (!curLine.empty()) {
            if (!ingestLine(curLine)) return 2;
        }
    }

    char shaHex[65];
    sha.finishHex(shaHex);
    long D = 0, checked = 0, total = 0, mx = 0;
    clock_t start = clock();
    for (const auto &row : rows) {
        ++D;
        for (int i = 0; i < m; ++i) mate[i] = row.mvec[i];
        forms();
        if (row.hasExpected && row.expected != nc) {
            fprintf(stderr, "linea %ld: recuento inválido %d (generados %d)\n", D, row.expected, nc);
            return 2;
        }
        if (nc < n1 - 2) continue;
        ++checked;
        nodes = 0;
        prepare();
        zeros(0, 0, Bits{}, nc - (n1 - 2));
        total += nodes;
        mx = max(mx, nodes);
        if (writeError) return 1;
    }

    double elapsed = double(clock() - start) / CLOCKS_PER_SEC;
    if (getenv("STATS")) {
        if (fprintf(stderr, "zero_nodes %ld witness_nodes %ld fallback_calls %ld fallback_nodes %ld\n",
                    zeroNodes, witnessNodes, fallbackCalls, fallbackNodes) < 0 ||
            fflush(stderr) != 0 || ferror(stderr)) {
            writeError = true;
        }
    }
    if (printf("k=%d n=%d..%d diagrams %ld solutions %ld open 0 nodes %ld (largest %ld) time %.1f read %ld checked %ld wmax %d input_sha256 %s\n",
               k, n1, n2, D, found, total, mx, elapsed, D, checked, wmax, shaHex) < 0 ||
        fflush(stdout) != 0 || ferror(stdout)) {
        writeError = true;
    }
    return writeError ? 1 : 0;
}
