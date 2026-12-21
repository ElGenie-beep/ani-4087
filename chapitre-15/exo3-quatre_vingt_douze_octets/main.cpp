#include <cstdio>
#include <cstring>
#include <vector>

static void caracteristiques(const char *nom, long long &taille, long long &align) {
    taille = 1;
    align = 1;
    if (!std::strcmp(nom, "U8") || !std::strcmp(nom, "BOOL")) { taille = 1; align = 1; }
    else if (!std::strcmp(nom, "U16")) { taille = 2; align = 2; }
    else if (!std::strcmp(nom, "U32") || !std::strcmp(nom, "F32")) { taille = 4; align = 4; }
    else if (!std::strcmp(nom, "F64")) { taille = 8; align = 8; }
    else if (!std::strcmp(nom, "VEC3")) { taille = 12; align = 4; }
    else if (!std::strcmp(nom, "QUAT")) { taille = 16; align = 4; }
    else if (!std::strcmp(nom, "POSE")) { taille = 28; align = 4; }
}

int main() {
    int K;
    if (std::scanf("%d", &K) != 1) return 0;
    std::vector<std::vector<char> > noms;
    for (int i = 0; i < K; i++) {
        std::vector<char> nom(32, 0);
        if (std::scanf("%31s", nom.data()) != 1) break;
        noms.push_back(nom);
    }
    int L;
    if (std::scanf("%d", &L) != 1) L = 0;
    std::vector<long long> P, H;
    for (int i = 0; i < L; i++) {
        long long p, h;
        if (std::scanf("%lld %lld", &p, &h) != 2) break;
        P.push_back(p);
        H.push_back(h);
    }
    long long fin = 0, brut = 0, maxAlign = 1;
    for (size_t i = 0; i < noms.size(); i++) {
        long long t, a;
        caracteristiques(noms[i].data(), t, a);
        long long debut = ((fin + a - 1) / a) * a;
        std::printf("%d %s %lld\n", static_cast<int>(i + 1), noms[i].data(), debut);
        fin = debut + t;
        brut += t;
        if (a > maxAlign) maxAlign = a;
    }
    long long s = noms.empty() ? 0 : ((fin + maxAlign - 1) / maxAlign) * maxAlign;
    std::printf("BRUT %lld\n", brut);
    std::printf("STRUCTURE %lld\n", s);
    std::printf("DATAGRAMME %lld\n", s + 28);
    for (size_t i = 0; i < P.size(); i++) {
        long long o = s * P[i] * H[i];
        long long dixiemes = (o * 10 + 512) / 1024;
        std::printf("%lld %lld %lld %lld.%lld\n", P[i], H[i], o, dixiemes / 10, dixiemes % 10);
    }
    return 0;
}
//Resultat execution
//1 U32 0
//2 POSE 4
//3 POSE 32
//4 POSE 60
//5 BOOL 88
//BRUT 89
//STRUCTURE 92
//DATAGRAMME 120
//2 20 3680 3.6
//8 20 14720 14.4
//16 72 105984 103.5
