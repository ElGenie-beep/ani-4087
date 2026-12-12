#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

struct Mur { long long x1, z1, x2, z2; };

static int signe(long long a) { return (a > 0) - (a < 0); }

static int orient(long long ax, long long az, long long bx, long long bz, long long cx, long long cz) {
    return signe((bx - ax) * (cz - az) - (bz - az) * (cx - ax));
}

static bool dans(long long ax, long long az, long long bx, long long bz, long long px, long long pz) {
    return std::min(ax, bx) <= px && px <= std::max(ax, bx) && std::min(az, bz) <= pz && pz <= std::max(az, bz);
}

// segments [p1,p2] et [q1,q2] : intersection, bouts et points alignes compris
static bool coupe(long long p1x, long long p1z, long long p2x, long long p2z,
                  long long q1x, long long q1z, long long q2x, long long q2z) {
    int o1 = orient(p1x, p1z, p2x, p2z, q1x, q1z);
    int o2 = orient(p1x, p1z, p2x, p2z, q2x, q2z);
    int o3 = orient(q1x, q1z, q2x, q2z, p1x, p1z);
    int o4 = orient(q1x, q1z, q2x, q2z, p2x, p2z);
    if (o1 != o2 && o3 != o4) return true;
    if (o1 == 0 && dans(p1x, p1z, p2x, p2z, q1x, q1z)) return true;
    if (o2 == 0 && dans(p1x, p1z, p2x, p2z, q2x, q2z)) return true;
    if (o3 == 0 && dans(q1x, q1z, q2x, q2z, p1x, p1z)) return true;
    if (o4 == 0 && dans(q1x, q1z, q2x, q2z, p2x, p2z)) return true;
    return false;
}
//
int main() {
    long long e, sx, sz;
    if (std::scanf("%lld %lld %lld", &e, &sx, &sz) != 3) return 0;
    int W;
    if (std::scanf("%d", &W) != 1) W = 0;
    std::vector<Mur> murs;
    for (int i = 0; i < W; i++) {
        Mur m;
        if (std::scanf("%lld %lld %lld %lld", &m.x1, &m.z1, &m.x2, &m.z2) != 4) break;
        murs.push_back(m);
    }
    int N;
    if (std::scanf("%d", &N) != 1) N = 0;
    long long cx[3] = {sx, sx + e, sx};
    long long cz[3] = {sz, sz, sz + e};
    long long prev1 = 0, prev3 = 0, s1 = 0, s3 = 0;
    for (int i = 1; i <= N; i++) {
        long long lx, lz;
        if (std::scanf("%lld %lld", &lx, &lz) != 2) break;
        int bloque[3] = {0, 0, 0};
        for (int r = 0; r < 3; r++)
            for (size_t m = 0; m < murs.size(); m++)
                if (coupe(lx, lz, cx[r], cz[r], murs[m].x1, murs[m].z1, murs[m].x2, murs[m].z2)) { bloque[r] = 1; break; }
        int b1 = bloque[0];
        int b3 = bloque[0] + bloque[1] + bloque[2];
        long long v1 = 1000 - 700 * b1, c1 = 1000 - 900 * b1;
        long long v3 = std::llround(1000.0 - 700.0 * b3 / 3.0), c3 = 1000 - 300 * b3;
        if (i > 1) {
            s1 = std::max(s1, std::llabs(v1 - prev1));
            s3 = std::max(s3, std::llabs(v3 - prev3));
        }
        prev1 = v1;
        prev3 = v3;
        std::printf("%d UN %d %lld %lld TROIS %d %lld %lld\n", i, b1, v1, c1, b3, v3, c3);
    }
    std::printf("SAUT_MAX UN %lld TROIS %lld\n", s1, s3);
    return 0;
}
