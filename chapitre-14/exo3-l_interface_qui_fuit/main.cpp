#include <cstdio>
#include <cstdlib>

static long long pas(long long ecart) {
    long long s = ecart / 2;
    if (s == 0 && ecart != 0) s = (ecart > 0) ? 1 : -1;
    return s;
}

int main() {
    long long A, T, K;
    if (std::scanf("%lld %lld %lld", &A, &T, &K) != 3) return 0;
    long long lacM = 0, lacT = 0;
    long long ecM = A, ecT = A;
    long long luM = -1, luT = -1;
    for (long long t = 0; t <= K; t++) {
        if (t > 0) {
            lacM += pas(ecM);
            ecM = A - lacM;
            lacT += pas(ecT);
            ecT = A;
        }
        if (luM < 0 && std::llabs(ecM) <= T) luM = t;
        if (luT < 0 && std::llabs(ecT) <= T) luT = t;
        std::printf("%lld %lld %lld %lld %lld\n", t, lacM, ecM, lacT, ecT);
    }
    if (luM >= 0) std::printf("MONDE LU %lld\n", luM);
    else std::printf("MONDE JAMAIS\n");
    if (luT >= 0) std::printf("TETE LU %lld\n", luT);
    else std::printf("TETE JAMAIS\n");
    return 0;
}

//Resultat execution
//0 0 30 0 30
//1 15 15 15 30
//2 22 8 30 30
//3 26 4 45 30
//4 28 2 60 30
//5 29 1 75 30
//6 30 0 90 30
//MONDE LU 4
//TETE JAMAIS
