#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

int main() {
    double B, D, W;
    double t1, x1, t2, x2;
    int M;
    if (std::scanf("%lf %lf %lf", &B, &D, &W) != 3) return 0;
    if (std::scanf("%lf %lf %lf %lf", &t1, &x1, &t2, &x2) != 4) return 0;
    if (std::scanf("%d", &M) != 1) M = 0;
    double v = (x2 - x1) / (t2 - t1);
    int dehorsSans = 0, dehorsAvec = 0;
    for (int i = 0; i < M; i++) {
        double u;
        if (std::scanf("%lf", &u) != 1) break;
        double e = u - t2;
        long long xs = std::llround(x2 + v * e);
        const char *es = (std::llabs(xs) > W) ? "DEHORS" : "DEDANS";
        if (std::llabs(xs) > W) dehorsSans++;
        if (e > D) {
            std::printf("%.0f SANS %lld %s AVEC ABSENT\n", u, xs, es);
        } else {
            long long xa = std::llround(x2 + v * std::min(e, B));
            const char *ea = (std::llabs(xa) > W) ? "DEHORS" : "DEDANS";
            if (std::llabs(xa) > W) dehorsAvec++;
            std::printf("%.0f SANS %lld %s AVEC %lld %s\n", u, xs, es, xa, ea);
        }
    }
    std::printf("DEHORS SANS %d AVEC %d\n", dehorsSans, dehorsAvec);
    return 0;
}
