#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    int N = 0;
    if (!(std::cin >> N)) N = 0;
    std::map<int, std::string> stable, reutilise;
    std::map<std::string, int> idStable, idReutilise;
    int compteur = 1;
    std::vector<int> gardeS, gardeR;
    std::vector<std::string> gardeNom;
    int erreurs = 0;
    for (int i = 0; i < N; i++) {
        std::string op;
        if (!(std::cin >> op)) break;
        if (op == "AJOUT") {
            std::string nom;
            std::cin >> nom;
            stable[compteur] = nom;
            idStable[nom] = compteur;
            compteur++;
            int libre = 1;
            for (const auto &kv : reutilise) {
                if (kv.first == libre) libre++;
                else if (kv.first > libre) break;
            }
            reutilise[libre] = nom;
            idReutilise[nom] = libre;
        } else if (op == "SUPPR") {
            std::string nom;
            std::cin >> nom;
            auto s = idStable.find(nom);
            if (s != idStable.end()) { stable.erase(s->second); idStable.erase(s); }
            auto r = idReutilise.find(nom);
            if (r != idReutilise.end()) { reutilise.erase(r->second); idReutilise.erase(r); }
        } else if (op == "GARDE") {
            std::string nom;
            std::cin >> nom;
            gardeS.push_back(idStable.count(nom) ? idStable[nom] : 0);
            gardeR.push_back(idReutilise.count(nom) ? idReutilise[nom] : 0);
            gardeNom.push_back(nom);
        } else if (op == "RETROUVE") {
            int g = 0;
            std::cin >> g;
            std::string x = "ABSENT", y = "ABSENT";
            if (g >= 1 && g <= static_cast<int>(gardeS.size())) {
                auto s = stable.find(gardeS[g - 1]);
                if (s != stable.end()) x = s->second;
                auto r = reutilise.find(gardeR[g - 1]);
                if (r != reutilise.end()) {
                    y = r->second;
                    if (y != gardeNom[g - 1]) erreurs++;
                }
            }
            std::cout << g << " STABLE " << x << " REUTILISE " << y << "\n";
        }
    }
    if (stable.empty()) std::cout << "AUCUN\n";
    else for (const auto &kv : stable) std::cout << kv.first << " " << kv.second << "\n";
    std::cout << "PROCHAIN " << compteur << "\n";
    std::cout << "ERREURS " << erreurs << "\n";
    return 0;
}

//Resultat execution
//1 STABLE ABSENT REUTILISE chaise
//1 mur_nord
//2 mur_sud
//4 chaise
//5 lampe
//PROCHAIN 6
//ERREURS 1
