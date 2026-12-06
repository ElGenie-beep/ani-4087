#include <cmath>
#include <iostream>

int main() {
    const double PI = 3.14159265358979323846;

    long long v = 0;   // vitesse maximale, en mm par seconde
    long long dz = 0;  // zone morte du manche, en millièmes
    long long n = 0;   // nombre d'images
    std::cin >> v >> dz >> n;

    if (n == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    double x = 0.0;         // décalage accumulé, gardé en double
    double z = 0.0;
    double distance = 0.0;  // somme des longueurs de pas

    for (long long i = 1; i <= n; ++i) {
        long long lacet = 0, tangage = 0, sx = 0, sy = 0, dt = 0;
        std::cin >> lacet >> tangage >> sx >> sy >> dt;

        const char* etat = "MARCHE";
        const long long carre = sx * sx + sy * sy;

        if (carre < dz * dz) {
            // zone morte : on compare les carrés, en entiers, sans racine
            etat = "ZONE_MORTE";
        } else {
            const double lac = static_cast<double>(lacet) * PI / 180.0;
            const double tan = static_cast<double>(tangage) * PI / 180.0;

            // avant du regard, composante verticale laissée de côté (aplatissement)
            double fx = -std::sin(lac) * std::cos(tan);
            double fz = -std::cos(lac) * std::cos(tan);
            const double longueur = std::sqrt(fx * fx + fz * fz);

            if (longueur <= 0.0001) {
                // regard vertical : garde-fou, on ne divise pas
                etat = "VERTICAL";
            } else {
                // on renormalise pour ne pas ralentir tête baissée
                fx /= longueur;
                fz /= longueur;
                // la droite, dans le plan du sol
                const double rx = -fz;
                const double rz = fx;

                const double a = std::sqrt(static_cast<double>(carre)) / 1000.0;
                const double m = static_cast<double>(dz) / 1000.0;
                const double u = (a - m) / (1.0 - m);  // part utile du manche
                const double d = static_cast<double>(v) * u * static_cast<double>(dt) / 1000.0;

                const double nx = static_cast<double>(sx) / (1000.0 * a);
                const double ny = static_cast<double>(sy) / (1000.0 * a);
                const double px = (fx * ny + rx * nx) * d;
                const double pz = (fz * ny + rz * nx) * d;

                x += px;
                z += pz;
                distance += std::sqrt(px * px + pz * pz);
            }
        }
        // on n'arrondit qu'à l'affichage
        std::cout << i << " " << std::llround(x) << " " << std::llround(z) << " " << etat << "\n";
    }
    std::cout << "DISTANCE " << std::llround(distance) << "\n";
    return 0;
}

//Resultat execution
//1 0 -250 MARCHE
//2 0 -500 MARCHE
//3 -44 -500 MARCHE
//4 -44 -500 VERTICAL
//5 -44 -500 ZONE_MORTE
//6 206 -500 MARCHE
//DISTANCE 794
