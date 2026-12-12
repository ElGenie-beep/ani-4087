#include <cmath>
#include <cstdio>

int main() {
    const double PI = 3.14159265358979323846;
    long long L, C, px, pz, nx, nz, h;
    int P;
    if (std::scanf("%lld %lld", &L, &C) != 2) return 0;
    if (std::scanf("%lld %lld %lld %lld %lld", &px, &pz, &nx, &nz, &h) != 5) return 0;
    if (std::scanf("%d", &P) != 1) P = 0;
    double D = static_cast<double>(L) / static_cast<double>(C);
    double A = 20.0 / D;
    int lisibles = 0;
    bool retenue = false;
    double dmax = 0.0;
    for (int i = 1; i <= P; i++) {
        long long x, z;
        if (std::scanf("%lld %lld", &x, &z) != 2) break;
        long long vx = x - px, vz = z - pz;
        if (vx * nx + vz * nz <= 0) {
            std::printf("%d DOS\n", i);
            continue;
        }
        long long q = vx * vx + vz * vz;
        double d = std::sqrt(static_cast<double>(q));
        long long dr = std::llround(d);
        if (q < 250000) {
            std::printf("%d %lld TROP_PRES\n", i, dr);
            continue;
        }
        double a = 2.0 * std::atan(static_cast<double>(h) / (2.0 * d)) * 180.0 / PI;
        double p = a * D;
        const char *verdict = "LISIBLE";
        if (p < 12.0) verdict = "ILLISIBLE";
        else if (p < 20.0) verdict = "PENIBLE";
        else lisibles++;
        if (!retenue || d > dmax) dmax = d;
        retenue = true;
        std::printf("%d %lld %.1f %s\n", i, dr, p, verdict);
    }
    std::printf("LISIBLE %d SUR %d\n", lisibles, P);
    if (retenue) {
        double m = 2.0 * dmax * std::tan(A * PI / 180.0 / 2.0);
        std::printf("HAUTEUR_MIN %lld\n", static_cast<long long>(std::ceil(m)));
    } else {
        std::printf("HAUTEUR_MIN AUCUNE\n");
    }
    return 0;
}

//Resultat execution
//1 1000 49.1 LISIBLE
//2 2864 17.2 PENIBLE
//3 300 TROP_PRES
//4 DOS
//5 6325 7.8 ILLISIBLE
//LISIBLE 1 SUR 5
//HAUTEUR_MIN 103
