#include <cstdio>
#include <cstdlib>

static long long racine(long long n) {
    long long r = 0;
    while ((r + 1) * (r + 1) <= n) {
        long long pas = 1;
        while ((r + 2 * pas) * (r + 2 * pas) <= n) pas *= 2;
        r += pas;
    }
    return r;
}

static const char *cote(long long vx, long long vz, long long k) {
    static const long long dr[4][2] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
    long long R = vx * dr[k][0] + vz * dr[k][1];
    return (R > 0) ? "DROITE" : (R < 0) ? "GAUCHE" : "AXE";
}
//
int main() {
    long long sx, sz;
    int N;
    if (std::scanf("%lld %lld", &sx, &sz) != 2) return 0;
    if (std::scanf("%d", &N) != 1) N = 0;
    long long ox = 0, oz = 0, ecart = 0;
    for (int t = 1; t <= N; t++) {
        long long hx, hz, k, mx, mz;
        if (std::scanf("%lld %lld %lld %lld %lld", &hx, &hz, &k, &mx, &mz) != 5) break;
        ox += mx;
        oz += mz;
        k = ((k % 4) + 4) % 4;
        long long ax = hx + ox, az = hz + oz;
        long long vx = sx - ax, vz = sz - az;
        long long wx = sx - hx, wz = sz - hz;
        long long d1 = racine(vx * vx + vz * vz);
        long long d2 = racine(wx * wx + wz * wz);
        long long e = std::llabs(d1 - d2);
        if (e > ecart) ecart = e;
        std::printf("%d AVEC %lld %s SANS %lld %s\n", t, d1, cote(vx, vz, k), d2, cote(wx, wz, k));
    }
    std::printf("ECART_MAX %lld\n", ecart);
    return 0;
}
