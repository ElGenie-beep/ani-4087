#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

static double borne(double g) {
    if (g < 0.0) return 0.0;
    if (g > 1.0) return 1.0;
    return g;
}

int main() {
    int K;
    if (std::scanf("%d", &K) != 1) return 0;
    struct Conf { std::string modele; double mn, mx, c; };
    std::vector<Conf> confs;
    for (int i = 0; i < K; i++) {
        char nom[32];
        long long mn, mx, r;
        if (std::scanf("%31s %lld %lld %lld", nom, &mn, &mx, &r) != 4) break;
        confs.push_back({nom, static_cast<double>(mn), static_cast<double>(mx), static_cast<double>(r) / 100.0});
    }
    int N;
    if (std::scanf("%d", &N) != 1) N = 0;
    std::vector<long long> dists;
    for (int i = 0; i < N; i++) {
        long long d;
        if (std::scanf("%lld", &d) != 1) break;
        dists.push_back(d);
    }
    for (size_t i = 0; i < confs.size(); i++) {
        const Conf &c = confs[i];
        long long hi = 0, lo = 1000;
        for (size_t j = 0; j < dists.size(); j++) {
            double d = static_cast<double>(dists[j]);
            double g = 1.0;
            if (c.modele == "INVERSE") {
                if (d < c.mn) g = 1.0;
                else if (d > c.mx) g = 0.0;
                else g = c.mn / (c.mn + c.c * (d - c.mn));
            } else if (c.modele == "LINEAIRE") {
                g = borne(1.0 - c.c * (d - c.mn) / (c.mx - c.mn));
            } else if (c.modele == "EXPONENTIEL") {
                if (d < c.mn) g = 1.0;
                else g = borne(std::pow(d / c.mn, -c.c));
            }
            long long gi = std::llround(g * 1000.0);
            hi = std::max(hi, gi);
            lo = std::min(lo, gi);
            std::printf("%d %lld %lld.%03lld\n", static_cast<int>(i + 1), dists[j], gi / 1000, gi % 1000);
        }
        long long e = dists.empty() ? 0 : hi - lo;
        std::printf("%d ECART %lld.%03lld\n", static_cast<int>(i + 1), e / 1000, e % 1000);
    }
    return 0;
}

//Resultat execution

