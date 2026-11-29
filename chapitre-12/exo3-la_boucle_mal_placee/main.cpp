#include <iostream>
#include <string>

int main() {
    // v : vitesse en mm/s (peut être négative ou nulle)
    // dt : pas de temps d'une image en ms
    // t : nombre d'images
    long long v = 0;
    long long dt = 0;
    long long t = 0;
    std::cin >> v >> dt >> t;

    // mm/s x ms = micromètres : toutes les positions sont en micromètres.
    // C'est là que l'objet doit arriver.
    const long long attendue = t * v * dt;
    std::cout << "ATTENDUE " << attendue << "\n";

    int n = 0;  // nombre de boucles à juger
    std::cin >> n;

    int fausses = 0;

    for (int i = 1; i <= n; ++i) {
        long long e = 0;  // nombre d'yeux : 1 en mono, 2 en stéréo
        std::string d;    // DEHORS ou DEDANS
        long long k = 1;  // le pas est divisé par k
        std::cin >> e >> d >> k;

        // Nombre de mises à jour par image : une seule si elle est écrite avant
        // la boucle des yeux, une par oeil si elle est écrite dedans
        const long long u = (d == "DEDANS") ? e : 1;

        // Chaque mise à jour avance l'objet de v * dt / k. On divise à la fin,
        // sur le produit entier, tronqué vers zéro comme en C++
        // (y compris pour une vitesse négative).
        const long long position = t * u * v * dt / k;

        // Le verdict ne dépend que de u et de k, pas de ce qu'on voit :
        // un objet immobile (v = 0) peut avoir une boucle fausse.
        std::string verdict;
        if (u == k) {
            verdict = "JUSTE";
        } else if (u > k) {
            verdict = "TROP_VITE";
        } else {
            verdict = "TROP_LENT";
        }
        if (verdict != "JUSTE") {
            ++fausses;
        }

        std::cout << i << " MAJ " << u << " POSITION " << position << " " << verdict << "\n";
    }

    std::cout << "FAUSSES " << fausses << "\n";
    return 0;
}

 //resultat execution
//ATTENDUE 118800
//1 MAJ 1 POSITION 118800 JUSTE
//2 MAJ 2 POSITION 237600 TROP_VITE
//3 MAJ 2 POSITION 118800 JUSTE
//4 MAJ 1 POSITION 59400 TROP_LENT
//FAUSSES 2

