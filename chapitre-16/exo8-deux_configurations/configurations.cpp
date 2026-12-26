#include <cstdio>
#include <iostream>
#include <vector>

static void rapport(const char *nom, long long num, long long den) {
    long long x = (2 * num * 100 + den) / (2 * den);   // arrondi au plus proche
    std::printf("%s %lld.%02lld\n", nom, x / 100, x % 100);
}

int main() {
    long long F = 0, sd = 0, sr = 0, td = 0, tr = 0;
    int N = 0;
    if (!(std::cin >> F >> sd >> sr >> td >> tr >> N)) return 0;
    long long sommeD = 0, sommeR = 0;
    int fausses = 0, vrais = 0;
    for (int i = 1; i <= N; i++) {
        long long d = 0, r = 0;
        std::cin >> d >> r;
        sommeD += d;
        sommeR += r;
        bool okD = d * F <= 10000, okR = r * F <= 10000;
        const char *verdict;
        if (okD && okR) verdict = "RIEN";
        else if (!okD && okR) verdict = "FAUSSE_ALERTE";
        else if (!okD && !okR) verdict = "VRAI_PROBLEME";
        else verdict = "A_VERIFIER";
        if (!okD && okR) fausses++;
        if (!okR) vrais++;
        std::printf("%d %s %s %s\n", i, okD ? "OK" : "TROP", okR ? "OK" : "TROP", verdict);
    }
    rapport("TAILLE", sd, sr);
    rapport("DEMARRAGE", td, tr);
    if (N > 0) rapport("IMAGE", sommeD, sommeR);
    std::printf("FAUSSES_ALERTES %d VRAIS_PROBLEMES %d\n", fausses, vrais);
    return 0;
}
