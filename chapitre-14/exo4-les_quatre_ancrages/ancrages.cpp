#include <cstdio>
#include <cstdlib>

static void tourne(long long a, long long b, long long k, long long &x, long long &z) {
    switch (k) {
        case 0: x = a; z = b; break;
        case 1: x = b; z = -a; break;
        case 2: x = -a; z = -b; break;
        default: x = -b; z = a; break;
    }
}

static long long lacet(long long k) {
    return ((k % 4) + 4) % 4;
}

static bool vu(long long hx, long long hz, long long hk, long long x, long long z) {
    static const long long av[4][2] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
    static const long long dr[4][2] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
    long long vx = x - hx, vz = z - hz;
    long long F = vx * av[hk][0] + vz * av[hk][1];
    long long G = vx * dr[hk][0] + vz * dr[hk][1];
    return F > 0 && std::llabs(G) <= F;
}
//
int main() {
    long long mx, mz, bx, bz, tx, tz, ax, az;
    if (std::scanf("%lld %lld %lld %lld %lld %lld %lld %lld", &mx, &mz, &bx, &bz, &tx, &tz, &ax, &az) != 8) return 0;
    int N;
    if (std::scanf("%d", &N) != 1) N = 0;
    int total[4] = {0, 0, 0, 0};
    const char *noms[4] = {"MONDE", "CORPS", "MAIN", "TETE"};
    for (int t = 1; t <= N; t++) {
        long long hx, hz, hk, px, pz, pk;
        if (std::scanf("%lld %lld %lld %lld %lld %lld", &hx, &hz, &hk, &px, &pz, &pk) != 6) break;
        hk = lacet(hk);
        pk = lacet(pk);
        long long rx, rz;
        long long X[4], Z[4];
        X[0] = mx; Z[0] = mz;
        X[1] = hx + bx; Z[1] = hz + bz;
        tourne(ax, az, pk, rx, rz);
        X[2] = px + rx; Z[2] = pz + rz;
        tourne(tx, tz, hk, rx, rz);
        X[3] = hx + rx; Z[3] = hz + rz;
        for (int i = 0; i < 4; i++) {
            bool v = vu(hx, hz, hk, X[i], Z[i]);
            if (v) total[i]++;
            std::printf("%d %s %lld %lld %s\n", t, noms[i], X[i], Z[i], v ? "VU" : "HORS");
        }
    }
    std::printf("VU MONDE %d CORPS %d MAIN %d TETE %d\n", total[0], total[1], total[2], total[3]);
    return 0;
}
