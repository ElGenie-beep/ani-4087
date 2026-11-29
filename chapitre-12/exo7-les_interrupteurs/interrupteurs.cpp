#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// Un poste : son nom, son coût, et sa place dans l'entrée
struct Poste {
    std::string nom;
    long long cout;
    int ordre;
};

int main() {
    long long tout = 0;  // temps de la carte avec tous les postes allumés (microsecondes)
    int n = 0;           // nombre de postes
    std::cin >> tout >> n;

    std::vector<Poste> postes;
    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long t = 0;  // temps mesuré quand on coupe ce poste seul
        std::cin >> nom >> t;

        // Le coût du poste : ce que sa coupure fait gagner
        // (négatif si elle fait perdre du temps)
        postes.push_back(Poste{nom, tout - t, i});
    }

    // Du plus cher au moins cher. À coût égal, on garde l'ordre de l'entrée :
    // on départage donc par la place dans l'entrée.
    std::sort(postes.begin(), postes.end(), [](const Poste& a, const Poste& b) {
        if (a.cout != b.cout) {
            return a.cout > b.cout;
        }
        return a.ordre < b.ordre;
    });

    long long somme = 0;
    for (size_t i = 0; i < postes.size(); ++i) {
        std::cout << (i + 1) << " " << postes[i].nom << " " << postes[i].cout << "\n";
        somme += postes[i].cout;
    }

    // TOTAL : la somme des coûts. RESTE : le temps qu'aucun interrupteur ne touche.
    std::cout << "TOTAL " << somme << "\n";
    std::cout << "RESTE " << (tout - somme) << "\n";
    return 0;
}

