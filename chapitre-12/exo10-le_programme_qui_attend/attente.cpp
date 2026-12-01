#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// La médiane : la valeur à la place (n - 1) / 2 de la colonne triée,
// en comptant à partir de 0
long long mediane(std::vector<long long> colonne) {
    if (colonne.empty()) {
        return 0;  // garde-fou : une série sans mesure n'a pas de médiane
    }
    std::sort(colonne.begin(), colonne.end());
    return colonne[(colonne.size() - 1) / 2];
}

int main() {
    long long budget = 0;  // budget d'une image, en microsecondes
    int series = 0;        // nombre de séries de mesures
    std::cin >> budget >> series;

    if (series == 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    for (int s = 0; s < series; ++s) {
        std::string nom;
        int n = 0;  // nombre de mesures de la série
        std::cin >> nom >> n;

        // Trois colonnes : g (carte), c (processeur), i (intervalle entre images)
        std::vector<long long> gpu;
        std::vector<long long> cpu;
        std::vector<long long> intervalle;
        for (int k = 0; k < n; ++k) {
            long long g = 0;
            long long c = 0;
            long long i = 0;
            std::cin >> g >> c >> i;
            gpu.push_back(g);
            cpu.push_back(c);
            intervalle.push_back(i);
        }

        const long long g = mediane(gpu);
        const long long c = mediane(cpu);
        const long long i = mediane(intervalle);

        // La cadence vient de l'intervalle entre deux images, pas des temps de
        // travail : 1000000 / i, tronquée, avec la médiane de i
        const long long cadence = (i > 0) ? 1000000 / i : 0;

        // Un temps est grand quand deux fois sa médiane dépasse le budget
        const bool gGrand = 2 * g > budget;
        const bool cGrand = 2 * c > budget;

        std::string verdict;
        if (gGrand && cGrand) {
            verdict = "LES_DEUX";
        } else if (gGrand) {
            verdict = "CARTE";
        } else if (cGrand) {
            verdict = "PROCESSEUR";
        } else if (i > budget) {
            // Aucun temps n'est grand, et pourtant l'intervalle dépasse le
            // budget : le programme attend. On n'optimise pas un programme
            // qui attend.
            verdict = "ATTENTE";
        } else {
            verdict = "DANS_LE_BUDGET";
        }

        std::cout << nom << " GPU " << g << " CPU " << c << " INTERVALLE " << i
                  << " CADENCE " << cadence << " " << verdict << "\n";
    }
    return 0;
}

