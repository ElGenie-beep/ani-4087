#include <cstdlib>
#include <iostream>

int main() {
    long long seuil = 0;  // seuil, en millièmes
    long long cran = 0;   // angle d'un cran, en degrés
    std::cin >> seuil >> cran;

    long long n = 0;
    std::cin >> n;

    if (n == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    bool arme = false;      // au départ, le manche n'est pas armé
    long long cumul = 0;    // rotation cumulée, en degrés
    long long crans = 0;
    long long sansArmement = 0;

    for (long long i = 1; i <= n; ++i) {
        long long a = 0;
        std::cin >> a;
        const long long absA = std::llabs(a);

        long long pivot = 0;
        if (!arme && absA > seuil) {
            pivot = (a > 0) ? cran : -cran;
            arme = true;
        } else if (arme && 2 * absA < seuil) {
            arme = false;  // il faut relâcher sous la moitié du seuil
        }

        cumul += pivot;
        // ramené entre 0 et 359, même pour un cumul négatif
        const long long lacet = ((cumul % 360) + 360) % 360;

        if (pivot != 0) ++crans;
        if (absA > seuil) ++sansArmement;  // ce qu'aurait donné un programme sans armement

        std::cout << i << " " << pivot << " " << lacet << "\n";
    }

    std::cout << "CRANS " << crans << " SANS_ARMEMENT " << sansArmement << "\n";
    return 0;
}
  //Resultat execution
//1 0 0
//2 30 30
//3 0 30
//4 0 30
//5 0 30
//6 0 30
//7 0 30
//8 -30 0
//9 0 0
//10 0 0
//CRANS 2 SANS_ARMEMENT 6
