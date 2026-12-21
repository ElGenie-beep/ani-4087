#include <algorithm>
#include <cstdio>

int main() {
    int N;
    if (std::scanf("%d", &N) != 1) N = 0;
    bool premierSans = true, premierAvec = true;
    long long dernierNumSans = 0, dernierNumAvec = 0;
    long long dernierPosSans = 0, dernierPosAvec = 0;
    long long bondsSans = 0, bondsAvec = 0, reculSans = 0, reculAvec = 0;
    long long plusGrand = -1;
    long long desordre = 0, jetes = 0;
    for (int i = 1; i <= N; i++) {
        long long n, x;
        if (std::scanf("%lld %lld", &n, &x) != 2) break;
        if (plusGrand >= 0 && n < plusGrand) desordre++;
        plusGrand = std::max(plusGrand, n);
        // recepteur SANS : applique tout
        if (!premierSans) {
            if (n < dernierNumSans) bondsSans++;
            reculSans = std::max(reculSans, dernierPosSans - x);
        }
        premierSans = false;
        dernierNumSans = n;
        dernierPosSans = x;
        // recepteur AVEC : jette un numero strictement inferieur au dernier applique
        if (!premierAvec && n < dernierNumAvec) {
            jetes++;
            std::printf("%d %lld SANS %lld AVEC JETE\n", i, n, x);
        } else {
            if (!premierAvec) {
                if (n < dernierNumAvec) bondsAvec++;
                reculAvec = std::max(reculAvec, dernierPosAvec - x);
            }
            premierAvec = false;
            dernierNumAvec = n;
            dernierPosAvec = x;
            std::printf("%d %lld SANS %lld AVEC %lld\n", i, n, x, x);
        }
    }
    std::printf("BONDS SANS %lld AVEC %lld\n", bondsSans, bondsAvec);
    std::printf("RECUL_MAX SANS %lld AVEC %lld\n", reculSans, reculAvec);
    std::printf("DESORDRE %lld SUR %d\n", desordre, N);
    std::printf("JETES %lld\n", jetes);
    return 0;
}

//Resultat execution

