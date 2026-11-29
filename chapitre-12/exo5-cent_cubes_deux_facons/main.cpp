#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

// Un groupe : un maillage, un matériau, et le nombre d'objets qui les partagent
struct Groupe {
    std::string maillage;
    std::string materiau;
    long long objets;
};

int main() {
    long long yeux = 0;  // E : 1 ou 2
    long long m = 0;     // nombre maximal d'instances dans un ordre instancié
    long long c = 0;     // temps de processeur d'un ordre, en microsecondes
    std::cin >> yeux >> m >> c;

    long long n = 0;  // nombre d'objets
    std::cin >> n;

    // Les groupes dans l'ordre où leur premier objet apparaît, et un index
    // pour retrouver vite le groupe d'un couple (maillage, matériau)
    std::vector<Groupe> groupes;
    std::map<std::pair<std::string, std::string>, size_t> indexDuGroupe;

    for (long long i = 0; i < n; ++i) {
        std::string maillage;
        std::string materiau;
        std::cin >> maillage >> materiau;

        // Le même maillage avec deux matériaux fait deux groupes : on groupe
        // sur le COUPLE, pas sur le maillage seul
        const std::pair<std::string, std::string> cle(maillage, materiau);
        const auto trouve = indexDuGroupe.find(cle);
        if (trouve == indexDuGroupe.end()) {
            indexDuGroupe[cle] = groupes.size();
            groupes.push_back(Groupe{maillage, materiau, 1});
        } else {
            ++groupes[trouve->second].objets;
        }
    }

    if (groupes.empty()) {
        std::cout << "AUCUN GROUPE\n";
    }

    // Instanciés : un groupe de n objets part en paquets d'au plus M instances.
    // Il coûte k = n / M arrondi à l'entier supérieur, par oeil.
    long long sommeDesK = 0;
    for (const Groupe& g : groupes) {
        const long long k = (g.objets + m - 1) / m;
        sommeDesK += k;
        std::cout << "GROUPE " << g.maillage << " " << g.materiau << " " << g.objets
                  << " ORDRES " << k << "\n";
    }

    // Un par un : un ordre par objet et par oeil
    const long long o1 = yeux * n;
    // Instanciés : chaque oeil soumet ses propres ordres
    const long long o2 = yeux * sommeDesK;

    const long long x1 = o1 * c;
    const long long x2 = o2 * c;

    std::cout << "UN_PAR_UN " << o1 << " CPU " << x1 << "\n";
    std::cout << "INSTANCIE " << o2 << " CPU " << x2 << "\n";
    std::cout << "GAIN " << (x1 - x2) << "\n";
    return 0;
}

//Resultat execution
//GROUPE cube bois 4 ORDRES 1
//GROUPE cube pierre 2 ORDRES 1
//GROUPE lampe laiton 1 ORDRES 1
//UN_PAR_UN 14 CPU 168
//INSTANCIE 6 CPU 72
//GAIN 96
