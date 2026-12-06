#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    int p = 0;  // nombre de personnes
    int c = 0;  // nombre de configurations
    std::cin >> p >> c;

    std::vector<std::string> noms(static_cast<size_t>(c));
    for (int j = 0; j < c; ++j) {
        std::cin >> noms[static_cast<size_t>(j)];
    }

    if (p == 0) {
        std::cout << "AUCUNE PERSONNE\n";
        return 0;
    }

    std::vector<std::string> personnes;
    // notes[i][j] : la note de la personne i pour la configuration j (ordre de la ligne des noms)
    std::vector<std::vector<int>> notes;
    // passage[i][k] : la note donnée par la personne i à son k-ième essai
    std::vector<std::vector<int>> passage;
    // classements[i] : les indices de configuration, de la mieux notée à la moins bien notée
    std::vector<std::vector<int>> classements;

    for (int i = 0; i < p; ++i) {
        std::string nom;
        std::cin >> nom;
        personnes.push_back(nom);

        std::vector<int> ligne(static_cast<size_t>(c), 0);
        std::vector<int> ordre;  // notes dans l'ordre des essais
        for (int k = 0; k < c; ++k) {
            std::string config;
            int note = 0;
            std::cin >> config >> note;
            ordre.push_back(note);
            for (int j = 0; j < c; ++j) {
                if (noms[static_cast<size_t>(j)] == config) {
                    ligne[static_cast<size_t>(j)] = note;
                }
            }
        }
        notes.push_back(ligne);
        passage.push_back(ordre);

        // du mieux noté au moins bien noté ; à note égale, l'ordre de la ligne des noms
        std::vector<int> classement(static_cast<size_t>(c));
        for (int j = 0; j < c; ++j) {
            classement[static_cast<size_t>(j)] = j;
        }
        std::stable_sort(classement.begin(), classement.end(), [&ligne](int a, int b) {
            return ligne[static_cast<size_t>(a)] > ligne[static_cast<size_t>(b)];
        });
        classements.push_back(classement);
    }

    // un classement par personne
    for (int i = 0; i < p; ++i) {
        std::cout << personnes[static_cast<size_t>(i)];
        for (int j : classements[static_cast<size_t>(i)]) {
            std::cout << " " << noms[static_cast<size_t>(j)];
        }
        std::cout << "\n";
    }

    // les classements sont-ils tous les mêmes ?
    bool identiques = true;
    for (int i = 1; i < p; ++i) {
        if (classements[static_cast<size_t>(i)] != classements[0]) {
            identiques = false;
        }
    }
    std::cout << "IDENTIQUES " << (identiques ? "OUI" : "NON") << "\n";

    // la moyenne par configuration, en dixièmes : somme x 10 / P, tronquée
    for (int j = 0; j < c; ++j) {
        long long somme = 0;
        for (int i = 0; i < p; ++i) {
            somme += notes[static_cast<size_t>(i)][static_cast<size_t>(j)];
        }
        std::cout << "MOYENNE " << noms[static_cast<size_t>(j)] << " " << somme * 10 / p << "\n";
    }

    // la moyenne par rang de passage, en dixièmes : l'effet de l'ordre des essais
    for (int k = 0; k < c; ++k) {
        long long somme = 0;
        for (int i = 0; i < p; ++i) {
            somme += passage[static_cast<size_t>(i)][static_cast<size_t>(k)];
        }
        std::cout << "PASSAGE " << k + 1 << " " << somme * 10 / p << "\n";
    }

    // une configuration au même rang chez tout le monde : première, puis seconde
    for (int rang = 0; rang < 2; ++rang) {
        std::cout << (rang == 0 ? "PREMIER_PARTOUT" : "SECOND_PARTOUT");
        bool partout = (c > rang);
        if (partout) {
            const int cible = classements[0][static_cast<size_t>(rang)];
            for (int i = 1; i < p; ++i) {
                if (classements[static_cast<size_t>(i)][static_cast<size_t>(rang)] != cible) {
                    partout = false;
                }
            }
            if (partout) {
                std::cout << " " << noms[static_cast<size_t>(cible)];
            }
        }
        if (!partout) {
            std::cout << " AUCUNE";
        }
        std::cout << "\n";
    }
    return 0;
}
