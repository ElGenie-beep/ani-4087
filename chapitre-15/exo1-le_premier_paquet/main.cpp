#include <cstdio>

int main() {
    unsigned long long M;
    int N;
    if (std::scanf("%llu", &M) != 1) return 0;
    if (std::scanf("%d", &N) != 1) N = 0;
    int affiches = 0, soi = 0, invalides = 0;
    for (int i = 1; i <= N; i++) {
        int n;
        if (std::scanf("%d", &n) != 1) break;
        unsigned long long octets[8] = {0, 0, 0, 0, 0, 0, 0, 0};
        for (int j = 0; j < n; j++) {
            unsigned int b = 0;
            if (std::scanf("%x", &b) != 1) b = 0;
            if (j < 8) octets[j] = b;
        }
        if (n != 8) {
            invalides++;
            std::printf("%d INVALIDE\n", i);
            continue;
        }
        unsigned long long id = (octets[0] << 24) | (octets[1] << 16) | (octets[2] << 8) | octets[3];
        unsigned long long compteur = (octets[4] << 24) | (octets[5] << 16) | (octets[6] << 8) | octets[7];
        if (id == M) {
            soi++;
            std::printf("%d SOI\n", i);
        } else {
            affiches++;
            std::printf("%d %llu %llu\n", i, id, compteur);
        }
    }
    std::printf("RECUS %d SOI %d INVALIDES %d\n", affiches, soi, invalides);
    return 0;
}

//Resultat execution 
//1 42 1
//2 SOI
//3 42 256
//4 INVALIDE
//RECUS 2 SOI 1 INVALIDES 1
