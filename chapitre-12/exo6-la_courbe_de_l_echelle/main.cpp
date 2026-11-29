#include <iostream>
#include <string>

int main() {
    // Ligne 1 : CASQUE W H (taille recommandée par oeil) ou SIM L H (fenêtre)
    std::string type;
    long long premier = 0;
    long long hauteur = 0;
    std::cin >> type >> premier >> hauteur;

    long long largeurRecommandee = premier;
    if (type == "SIM") {
        // Le simulateur recommande une moitié de fenêtre par oeil : L / 2, tronqué
        largeurRecommandee = premier / 2;
    }
    const long long hauteurRecommandee = hauteur;

    // Ligne 2 : a (coût fixe), b (coût d'un million de pixels par oeil), T (budget)
    long long a = 0;
    long long b = 0;
    long long budget = 0;
    std::cin >> a >> b >> budget;

    // Ligne 3 : nombre d'échelles à essayer
    int n = 0;
    std::cin >> n;

    std::cout << "RECOMMANDE " << largeurRecommandee << " " << hauteurRecommandee << "\n";

    bool trouvee = false;
    long long meilleure = 0;

    for (int i = 0; i < n; ++i) {
        long long s = 0;  // échelle en pour cent
        std::cin >> s;

        // On borne l'échelle entre 20 et 200, et on affiche l'échelle bornée
        if (s < 20) {
            s = 20;
        }
        if (s > 200) {
            s = 200;
        }

        // Largeur et hauteur : tronquées, avec un plancher de 64 pixels
        long long w = largeurRecommandee * s / 100;
        long long h = hauteurRecommandee * s / 100;
        if (w < 64) {
            w = 64;
        }
        if (h < 64) {
            h = 64;
        }

        // Nombre de pixels d'un oeil
        const long long p = w * h;

        // Temps de la carte : a + b * p / 1000000, avec la division tronquée
        // faite à la fin. Pour ne jamais déborder, on écrit p = q * 1000000 + r :
        //   b * p / 1000000 = b * q + (b * r) / 1000000
        const long long q = p / 1000000;
        const long long r = p % 1000000;
        const long long gpu = a + b * q + (b * r) / 1000000;

        const bool ok = (gpu <= budget);
        std::cout << s << " " << w << " " << h << " " << p << " " << gpu << " "
                  << (ok ? "OK" : "TROP") << "\n";

        // La meilleure échelle est la plus grande qui tient, pas la dernière essayée
        if (ok && (!trouvee || s > meilleure)) {
            trouvee = true;
            meilleure = s;
        }
    }

    if (trouvee) {
        std::cout << "MEILLEURE " << meilleure << "\n";
    } else {
        std::cout << "MEILLEURE AUCUNE\n";
    }
    return 0;
}

 //Resultat execution
//RECOMMANDE 1800 1800
//50 900 900 810000 1791 OK
//70 1260 1260 1587600 2646 OK
//85 1530 1530 2340900 3474 OK
//100 1800 1800 3240000 4464 TROP
//120 2160 2160 4665600 6032 TROP
//MEILLEURE 85
