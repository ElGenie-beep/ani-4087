#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    long long budget = 0;   // budget d'une image, en microsecondes
    long long largeur = 0;  // largeur d'une classe d'histogramme
    long long n = 0;        // nombre d'images
    std::cin >> budget >> largeur >> n;

    if (n == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    // Les temps par image, dans l'ordre où ils arrivent (une ou plusieurs lignes)
    std::vector<long long> temps(static_cast<size_t>(n), 0);
    long long somme = 0;
    for (size_t i = 0; i < temps.size(); ++i) {
        std::cin >> temps[i];
        somme += temps[i];
    }

    // Une copie triée sert à la médiane, au maximum et à l'histogramme.
    // L'original garde l'ordre des images, dont on a besoin pour la série.
    std::vector<long long> tries = temps;
    std::sort(tries.begin(), tries.end());

    // La moyenne : somme divisée par N, tronquée
    std::cout << "MOYENNE " << somme / n << "\n";

    // La médiane : la valeur à la place (N - 1) / 2 des temps triés,
    // en comptant à partir de 0
    std::cout << "MEDIANE " << tries[static_cast<size_t>((n - 1) / 2)] << "\n";

    const long long maximum = tries.back();
    std::cout << "MAX " << maximum << "\n";

    // Les images hors budget : STRICTEMENT plus longues que le budget.
    // Une image égale au budget n'est pas hors budget.
    long long horsBudget = 0;
    for (size_t i = 0; i < temps.size(); ++i) {
        if (temps[i] > budget) {
            ++horsBudget;
        }
    }
    std::cout << "HORS_BUDGET " << horsBudget << "\n";
    std::cout << "POUR_MILLE " << horsBudget * 1000 / n << "\n";

    // L'histogramme. La première classe commence au multiple de la largeur
    // juste inférieur ou égal au plus petit temps. Chaque classe compte les
    // temps de a inclus à a + largeur exclu, et on affiche aussi les classes
    // vides, jusqu'à la classe qui contient le maximum.
    if (largeur <= 0) {
        largeur = 1;  // garde-fou : une largeur nulle n'aurait pas de sens
    }
    const long long debut = (tries[0] / largeur) * largeur;
    size_t suivant = 0;  // premier temps trié pas encore compté
    for (long long a = debut;; a += largeur) {
        long long compte = 0;
        while (suivant < tries.size() && tries[suivant] < a + largeur) {
            ++compte;
            ++suivant;
        }
        std::cout << "HISTO " << a << " " << compte << "\n";
        // Quand tous les temps sont comptés, on vient de passer la classe du maximum
        if (suivant == tries.size()) {
            break;
        }
    }

    // La série : la plus longue suite d'images hors budget consécutives,
    // et le numéro de sa première image (à partir de 1).
    // À longueur égale, on garde la première série (comparaison stricte).
    long long meilleureLongueur = 0;
    long long meilleurDebut = 0;
    long long courante = 0;
    for (size_t i = 0; i < temps.size(); ++i) {
        if (temps[i] > budget) {
            ++courante;
            if (courante > meilleureLongueur) {
                meilleureLongueur = courante;
                // la série courante a commencé courante - 1 images avant celle-ci
                meilleurDebut = static_cast<long long>(i) + 1 - (courante - 1);
            }
        } else {
            courante = 0;
        }
    }

    if (meilleureLongueur == 0) {
        std::cout << "SERIE 0\n";
    } else {
        std::cout << "SERIE " << meilleureLongueur << " DEBUT " << meilleurDebut << "\n";
    }
    return 0;
}

