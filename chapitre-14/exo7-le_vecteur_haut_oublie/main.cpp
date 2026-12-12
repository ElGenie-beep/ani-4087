#include <cstdio>

int main() {
    int N;
    if (std::scanf("%d", &N) != 1) N = 0;
    int incomplets = 0;
    for (int i = 1; i <= N; i++) {
        long long fx, fy, fz, ux, uy, uz, sx, sy, sz;
        if (std::scanf("%lld %lld %lld %lld %lld %lld %lld %lld %lld", &fx, &fy, &fz, &ux, &uy, &uz, &sx, &sy, &sz) != 9) break;
        long long rx = fy * uz - fz * uy;
        long long ry = fz * ux - fx * uz;
        long long rz = fx * uy - fy * ux;
        bool rNul = (rx == 0 && ry == 0 && rz == 0);
        bool uNul = (ux == 0 && uy == 0 && uz == 0);
        const char *cote;
        if (rNul) cote = "SANS_DROITE";
        else {
            long long R = sx * rx + sy * ry + sz * rz;
            cote = (R > 0) ? "DROITE" : (R < 0) ? "GAUCHE" : "MILIEU";
        }
        const char *haut;
        if (uNul) haut = "INCONNU";
        else {
            long long U = sx * ux + sy * uy + sz * uz;
            haut = (U > 0) ? "DESSUS" : (U < 0) ? "DESSOUS" : "NIVEAU";
        }
        long long F = sx * fx + sy * fy + sz * fz;
        const char *avant = (F > 0) ? "DEVANT" : (F < 0) ? "DERRIERE" : "TRAVERS";
        if (rNul || uNul) incomplets++;
        std::printf("%d %s %s %s\n", i, cote, haut, avant);
    }
    std::printf("INCOMPLETS %d SUR %d\n", incomplets, N);
    return 0;
}

//Resultat execution
//1 DROITE NIVEAU TRAVERS
//2 SANS_DROITE INCONNU TRAVERS
//3 GAUCHE NIVEAU TRAVERS
//4 MILIEU DESSUS TRAVERS
//INCOMPLETS 1 SUR 4
