#include <iostream>
#include <string>
#include <vector>

// Calcule d * 100 / d0, tronqué, sans jamais déborder sur 64 bits.
// On écrit d = q * d0 + r, d'où d * 100 / d0 = q * 100 + (r * 100) / d0,
// et (r * 100) / d0 s'obtient en ajoutant r cent fois, en retranchant d0
// dès qu'on la dépasse (le reste reste toujours inférieur à 2 * d0).
unsigned long long pourcentDe(unsigned long long d, unsigned long long d0) {
    const unsigned long long q = d / d0;
    const unsigned long long r = d % d0;

    unsigned long long reste = 0;
    unsigned long long partie = 0;
    for (int i = 0; i < 100; ++i) {
        reste += r;
        if (reste >= d0) {
            reste -= d0;
            ++partie;
        }
    }
    return q * 100 + partie;
}

int main() {
    int n = 0;  // nombre de configurations
    std::cin >> n;

    if (n == 0) {
        std::cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }

    std::vector<std::string> noms;
    std::vector<unsigned long long> debits;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        unsigned long long w = 0;  // largeur d'une image, en pixels
        unsigned long long h = 0;  // hauteur d'une image, en pixels
        unsigned long long y = 0;  // images par rafraîchissement : 2 pour un casque (une par oeil)
        unsigned long long f = 0;  // fréquence, en hertz
        std::cin >> nom >> w >> h >> y >> f;

        // Le débit en pixels par seconde, sur 64 bits : celui d'un casque
        // dépasse vite ce que tient un int
        const unsigned long long debit = w * h * y * f;

        noms.push_back(nom);
        debits.push_back(debit);
        std::cout << nom << " DEBIT " << debit << "\n";
    }

    // Chaque débit est comparé à celui de la PREMIÈRE configuration :
    // le rapport de la première vaut donc toujours 100.
    for (int i = 0; i < n; ++i) {
        std::cout << "RAPPORT " << noms[static_cast<size_t>(i)] << " "
                  << pourcentDe(debits[static_cast<size_t>(i)], debits[0]) << "\n";
    }

    // Le plus gourmand : le plus grand débit. En cas d'égalité, on garde
    // la première rencontrée (comparaison strictement supérieure).
    size_t meilleur = 0;
    for (size_t i = 1; i < debits.size(); ++i) {
        if (debits[i] > debits[meilleur]) {
            meilleur = i;
        }
    }
    std::cout << "PLUS_GOURMAND " << noms[meilleur] << "\n";
    return 0;
}

 //Resultat execution
//bureau DEBIT 221184000
//casque DEBIT 839808000
//autonome DEBIT 506511360
//RAPPORT bureau 100
//RAPPORT casque 379
//RAPPORT autonome 229
//PLUS_GOURMAND casque
