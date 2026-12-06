#include <iostream>
#include <string>
#include <vector>

// Un entier ne s'écrit qu'avec des chiffres, et doit tenir dans l'intervalle permis
bool entierDans(const std::string& valeur, long long min, long long max) {
    if (valeur.empty() || valeur.size() > 9) {
        return false;
    }
    for (char c : valeur) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    const long long nombre = std::stoll(valeur);
    return nombre >= min && nombre <= max;
}

// Un réglage : sa valeur courante, et si elle vient de l'entrée
struct Reglage {
    std::string cle;
    std::string valeur;
    bool choisi;
};

int main() {
    // les cinq clés, dans l'ordre d'affichage, avec leur défaut prudent
    std::vector<Reglage> reglages = {
        {"deplacement", "teleportation", false},
        {"rotation", "crans", false},
        {"angle", "30", false},
        {"vignettage", "modere", false},
        {"vitesse", "2500", false},
    };

    int n = 0;
    std::cin >> n;

    std::vector<std::string> refuses;
    std::vector<std::string> inconnues;

    for (int i = 0; i < n; ++i) {
        std::string cle, valeur;
        std::cin >> cle >> valeur;

        bool connue = false;
        bool permise = false;
        for (Reglage& r : reglages) {
            if (r.cle != cle) {
                continue;
            }
            connue = true;
            if (cle == "deplacement") {
                permise = (valeur == "teleportation" || valeur == "continu");
            } else if (cle == "rotation") {
                permise = (valeur == "crans" || valeur == "continue");
            } else if (cle == "angle") {
                permise = entierDans(valeur, 15, 90);
            } else if (cle == "vignettage") {
                permise = (valeur == "aucun" || valeur == "leger" ||
                           valeur == "modere" || valeur == "fort");
            } else if (cle == "vitesse") {
                permise = entierDans(valeur, 1000, 3000);
            }
            if (permise) {
                r.valeur = valeur;  // valeur permise : on la prend
                r.choisi = true;
            }
            // valeur refusée : la clé garde son défaut
            break;
        }

        if (!connue) {
            inconnues.push_back(cle);
        } else if (!permise) {
            refuses.push_back(cle);
        }
    }

    for (const Reglage& r : reglages) {
        std::cout << r.cle << " " << r.valeur << " " << (r.choisi ? "CHOISI" : "DEFAUT") << "\n";
    }
    // ces deux-là ne se choisissent pas
    std::cout << "acceleration aucune FIXE\n";
    std::cout << "vertical jamais FIXE\n";

    std::cout << "REFUSES";
    if (refuses.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& cle : refuses) std::cout << " " << cle;
    }
    std::cout << "\n";

    std::cout << "INCONNUES";
    if (inconnues.empty()) {
        std::cout << " AUCUNE";
    } else {
        for (const std::string& cle : inconnues) std::cout << " " << cle;
    }
    std::cout << "\n";
    return 0;
}

