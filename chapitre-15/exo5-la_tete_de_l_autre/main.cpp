#include <cmath>
#include <cstdio>
#include <cstring>

struct V { double x, y, z; };

static V croix(const V &p, const V &q) {
    V r = {p.y * q.z - p.z * q.y, p.z * q.x - p.x * q.z, p.x * q.y - p.y * q.x};
    return r;
}

static V tourne(double qx, double qy, double qz, double qw, const V &v) {
    V u = {qx, qy, qz};
    V c1 = croix(u, v);
    V c2 = croix(u, c1);
    V r = {v.x + 2.0 * qw * c1.x + 2.0 * c2.x, v.y + 2.0 * qw * c1.y + 2.0 * c2.y, v.z + 2.0 * qw * c1.z + 2.0 * c2.z};
    return r;
}

static long long milli(double a) {
    return std::llround(a * 1000.0);
}

int main() {
    const double PI = 3.14159265358979323846;
    char mot[16];
    int N;
    if (std::scanf("%15s", mot) != 1) return 0;
    if (std::scanf("%d", &N) != 1) N = 0;
    bool wxyz = (std::strcmp(mot, "WXYZ") == 0);
    int erreurs = 0;
    for (int i = 1; i <= N; i++) {
        long long a, b;
        if (std::scanf("%lld %lld", &a, &b) != 2) break;
        double ha = a * PI / 180.0 / 2.0, hb = b * PI / 180.0 / 2.0;
        double x = std::cos(ha) * std::sin(hb);
        double y = std::sin(ha) * std::cos(hb);
        double z = -std::sin(ha) * std::sin(hb);
        double w = std::cos(ha) * std::cos(hb);
        double rx = x, ry = y, rz = z, rw = w;
        if (wxyz) { rw = x; rx = y; ry = z; rz = w; }
        V avant = {0, 0, -1}, haut = {0, 1, 0};
        V a1 = tourne(x, y, z, w, avant), h1 = tourne(x, y, z, w, haut);
        V a2 = tourne(rx, ry, rz, rw, avant), h2 = tourne(rx, ry, rz, rw, haut);
        long long e[6] = {milli(a1.x), milli(a1.y), milli(a1.z), milli(h1.x), milli(h1.y), milli(h1.z)};
        long long r[6] = {milli(a2.x), milli(a2.y), milli(a2.z), milli(h2.x), milli(h2.y), milli(h2.z)};
        bool avantOk = (e[0] == r[0] && e[1] == r[1] && e[2] == r[2]);
        bool hautOk = (e[3] == r[3] && e[4] == r[4] && e[5] == r[5]);
        const char *verdict = "JUSTE";
        if (!avantOk) verdict = "FAUX";
        else if (!hautOk) verdict = "RENVERSE";
        if (!(avantOk && hautOk)) erreurs++;
        std::printf("%d ENVOYE %lld %lld %lld %lld %lld %lld\n", i, e[0], e[1], e[2], e[3], e[4], e[5]);
        std::printf("%d RECU %lld %lld %lld %lld %lld %lld %s\n", i, r[0], r[1], r[2], r[3], r[4], r[5], verdict);
    }
    std::printf("ERREURS %d SUR %d\n", erreurs, N);
    return 0;
}
//Resultat execution

