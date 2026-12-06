#include <cmath>
#include <iostream>

int main() {
    const double PI = 3.14159265358979323846;

    long long v = 0;  // vitesse, en mm par seconde
    long long n = 0;  // nombre de poses
    std::cin >> v >> n;

    if (n == 0) {
        std::cout << "AUCUNE POSE\n";
        return 0;
    }

    long long plonge = 0, monte = 0, lent = 0, roule = 0, garde = 0;

    for (long long i = 1; i <= n; ++i) {
        long long lacet = 0, tangage = 0, roulis = 0;
        std::cin >> lacet >> tangage >> roulis;

        const double lac = static_cast<double>(lacet) * PI / 180.0;
        const double tan = static_cast<double>(tangage) * PI / 180.0;
        const double rou = static_cast<double>(roulis) * PI / 180.0;

        // avant de la tête
        const double fx = -std::cos(tan) * std::sin(lac);
        const double fy = std::sin(tan);
        const double fz = -std::cos(tan) * std::cos(lac);
        // composante verticale de la droite
        const double ry = std::sin(rou) * std::cos(tan);

        const double plat = std::sqrt(fx * fx + fz * fz);  // part horizontale de l'avant

        // on arrondit chaque valeur avant de comparer
        const long long vy = std::llround(static_cast<double>(v) * fy);
        const long long h = std::llround(static_cast<double>(v) * plat);
        const long long ly = std::llround(static_cast<double>(v) * ry);

        const bool sPlonge = vy < 0;
        const bool sMonte = vy > 0;
        const bool sLent = h < v;
        const bool sRoule = ly != 0;
        const bool sGarde = plat <= 0.0001;  // testé avant tout arrondi

        std::cout << i << " " << vy << " " << h << " " << ly;
        if (!sPlonge && !sMonte && !sLent && !sRoule && !sGarde) {
            std::cout << " AUCUNE";
        } else {
            // ordre imposé : PLONGE, MONTE, LENT, ROULE, GARDE
            if (sPlonge) std::cout << " PLONGE";
            if (sMonte) std::cout << " MONTE";
            if (sLent) std::cout << " LENT";
            if (sRoule) std::cout << " ROULE";
            if (sGarde) std::cout << " GARDE";
        }
        std::cout << "\n";

        if (sPlonge) ++plonge;
        if (sMonte) ++monte;
        if (sLent) ++lent;
        if (sRoule) ++roule;
        if (sGarde) ++garde;
    }

    std::cout << "PLONGE " << plonge << " MONTE " << monte << " LENT " << lent
              << " ROULE " << roule << " GARDE " << garde << "\n";
    return 0;
}

 //Resultat execution
//1 0 2500 0 AUCUNE
//2 -1607 1915 0 PLONGE LENT
//3 1057 2266 0 MONTE LENT
//4 0 2500 855 ROULE
//5 -2500 0 0 PLONGE LENT GARDE
//PLONGE 2 MONTE 1 LENT 3 ROULE 1 GARDE 1
