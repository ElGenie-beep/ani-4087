#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    int n = 0;  // nombre d'images mesurées
    std::cin >> n;

    if (n == 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    // Cinq colonnes : g (carte), c (processeur), o (ordres),
    // e (objets éliminés), l (lots). Chaque colonne se trie SEULE,
    // sans toucher aux autres.
    const int nombreDeColonnes = 5;
    const std::string noms[nombreDeColonnes] = {"GPU", "CPU", "ORDRES", "ELIMINES", "LOTS"};
    std::vector<long long> colonnes[nombreDeColonnes];

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < nombreDeColonnes; ++j) {
            long long valeur = 0;
            std::cin >> valeur;
            colonnes[j].push_back(valeur);
        }
    }

    long long medianes[nombreDeColonnes] = {0, 0, 0, 0, 0};

    for (int j = 0; j < nombreDeColonnes; ++j) {
        std::sort(colonnes[j].begin(), colonnes[j].end());

        // La médiane est la valeur à la place (n - 1) / 2, en comptant à partir
        // de 0 et avec une division tronquée. Avec un nombre pair de valeurs,
        // c'est donc la plus petite des deux valeurs du milieu.
        medianes[j] = colonnes[j][static_cast<size_t>((n - 1) / 2)];

        // Le maximum est la dernière valeur de la colonne triée
        const long long maximum = colonnes[j].back();

        std::cout << noms[j] << " MEDIANE " << medianes[j] << " MAX " << maximum << "\n";
    }

    // On compare les MÉDIANES de g et de c (pas leurs maximums) : un seul pic
    // ne fait pas une limite.
    if (medianes[0] > medianes[1]) {
        std::cout << "LIMITE CARTE\n";
    } else if (medianes[1] > medianes[0]) {
        std::cout << "LIMITE PROCESSEUR\n";
    } else {
        std::cout << "LIMITE EGALITE\n";
    }
    return 0;
}

 //Resultat execution 
//GPU MEDIANE 6100 MAX 7400
//CPU MEDIANE 3100 MAX 3300
//ORDRES MEDIANE 42 MAX 45
//ELIMINES MEDIANE 7 MAX 8
//LOTS MEDIANE 42 MAX 45
//LIMITE CARTE

