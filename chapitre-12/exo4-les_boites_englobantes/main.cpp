#include <iostream>

// Teste une boîte (centre x z, demi-côtés hx hz) vue d'une caméra (cx, cz)
// qui regarde dans la direction k (en quarts de tour).
// Renvoie vrai si l'objet est éliminé.
bool estElimine(long long x, long long z, long long hx, long long hz,
                long long cx, long long cz, int k, long long fond) {
    // On suppose que les trois bords tiennent pour les quatre coins,
    // puis un seul coin qui n'est pas dehors suffit à casser le bord.
    bool toutDehorsDroite = true;
    bool toutDehorsGauche = true;
    bool toutDehorsFond = true;

    // Les quatre coins de la boîte : x +- hx, z +- hz
    for (int signeX = -1; signeX <= 1; signeX += 2) {
        for (int signeZ = -1; signeZ <= 1; signeZ += 2) {
            // 1) on retranche la position de la caméra
            const long long px = x + signeX * hx - cx;
            const long long pz = z + signeZ * hz - cz;

            // 2) on tourne le coin de k quarts de tour,
            //    pour que la caméra regarde vers -z
            long long rx = px;
            long long rz = pz;
            switch (((k % 4) + 4) % 4) {
                case 0:
                    rx = px;
                    rz = pz;
                    break;
                case 1:
                    rx = pz;
                    rz = -px;
                    break;
                case 2:
                    rx = -px;
                    rz = -pz;
                    break;
                default:
                    rx = -pz;
                    rz = px;
                    break;
            }

            // 3) le champ est un angle droit avec trois bords.
            //    Un coin posé exactement sur un bord est dedans (comparaison stricte).
            if (!(rx + rz > 0)) {
                toutDehorsDroite = false;
            }
            if (!(rz - rx > 0)) {
                toutDehorsGauche = false;
            }
            if (!(rz < -fond)) {
                toutDehorsFond = false;
            }
        }
    }

    // Éliminé seulement si les quatre coins sont dehors d'un MÊME bord
    return toutDehorsDroite || toutDehorsGauche || toutDehorsFond;
}

int main() {
    long long fond = 0;  // F : distance maximale du champ, en centimètres
    int vues = 0;        // V : nombre de vues
    std::cin >> fond >> vues;

    if (vues == 0) {
        std::cout << "AUCUNE VUE\n";
        return 0;
    }

    // Les caméras : position vue de dessus, et direction en quarts de tour
    long long* cameraX = new long long[static_cast<size_t>(vues)];
    long long* cameraZ = new long long[static_cast<size_t>(vues)];
    int* direction = new int[static_cast<size_t>(vues)];
    for (int j = 0; j < vues; ++j) {
        std::cin >> cameraX[j] >> cameraZ[j] >> direction[j];
    }

    // Les objets : centre et demi-côtés de leur boîte
    int n = 0;
    std::cin >> n;
    long long* objetX = new long long[static_cast<size_t>(n > 0 ? n : 1)];
    long long* objetZ = new long long[static_cast<size_t>(n > 0 ? n : 1)];
    long long* demiX = new long long[static_cast<size_t>(n > 0 ? n : 1)];
    long long* demiZ = new long long[static_cast<size_t>(n > 0 ? n : 1)];
    for (int i = 0; i < n; ++i) {
        std::cin >> objetX[i] >> objetZ[i] >> demiX[i] >> demiZ[i];
    }

    for (int j = 0; j < vues; ++j) {
        int eliminesJustes = 0;
        int eliminesOublies = 0;

        for (int i = 0; i < n; ++i) {
            // Boîte juste : dans l'espace du monde, autour de la vraie position
            if (estElimine(objetX[i], objetZ[i], demiX[i], demiZ[i],
                           cameraX[j], cameraZ[j], direction[j], fond)) {
                ++eliminesJustes;
            }
            // Boîte oubliée : restée à l'origine, la position n'a pas été ajoutée
            if (estElimine(0, 0, demiX[i], demiZ[i],
                           cameraX[j], cameraZ[j], direction[j], fond)) {
                ++eliminesOublies;
            }
        }

        std::cout << "VUE " << (j + 1) << " JUSTE ELIMINES " << eliminesJustes
                  << " DESSINES " << (n - eliminesJustes) << "\n";
        std::cout << "VUE " << (j + 1) << " OUBLI ELIMINES " << eliminesOublies
                  << " DESSINES " << (n - eliminesOublies) << "\n";
    }

    delete[] cameraX;
    delete[] cameraZ;
    delete[] direction;
    delete[] objetX;
    delete[] objetZ;
    delete[] demiX;
    delete[] demiZ;
    return 0;
}

 //Resultat execution
//VUE 1 JUSTE ELIMINES 5 DESSINES 3
//VUE 1 OUBLI ELIMINES 0 DESSINES 8
//VUE 2 JUSTE ELIMINES 0 DESSINES 8
//VUE 2 OUBLI ELIMINES 0 DESSINES 8
