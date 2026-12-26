#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

static std::string normalise(std::string s) {
    for (char &c : s) {
        if (c == '\\') c = '/';
        else if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    while (!s.empty() && s.back() == '/') s.pop_back();
    return s;
}

static std::string dossier(const std::string &chemin) {
    size_t p = chemin.rfind('/');
    return p == std::string::npos ? std::string() : chemin.substr(0, p);
}

int main() {
    std::string machine, depot;
    int K = 0;
    if (!(std::cin >> machine >> depot >> K)) return 0;
    depot = normalise(depot);
    std::set<std::pair<std::string, std::string> > distincts;
    bool toutesIci = true, dansDepot = false;
    for (int i = 1; i <= K; i++) {
        std::string m, chemin;
        std::cin >> m >> chemin;
        chemin = normalise(chemin);
        bool ici = (m == machine);
        bool dedans = ici && chemin.compare(0, depot.size() + 1, depot + "/") == 0;
        if (!ici) toutesIci = false;
        if (dedans) dansDepot = true;
        std::cout << i << " " << (ici ? "ICI" : "AILLEURS") << " " << (dedans ? "DANS_LE_DEPOT" : "HORS_DU_DEPOT") << "\n";
        distincts.insert(std::make_pair(m, dossier(chemin)));
    }
    std::string mm, mchemin;
    std::cin >> mm >> mchemin;
    std::pair<std::string, std::string> ep(mm, dossier(normalise(mchemin)));
    bool probleme = dansDepot;
    int e = static_cast<int>(distincts.size());
    std::cout << "ENDROITS " << e << "\n";
    if (e < 3) { std::cout << "MANQUE_ENDROITS\n"; probleme = true; }
    if (toutesIci) { std::cout << "AUCUNE_COPIE_AILLEURS\n"; probleme = true; }
    if (distincts.count(ep)) { std::cout << "MOT_DE_PASSE_A_COTE\n"; probleme = true; }
    std::cout << (probleme ? "FICHE_A_REPRENDRE" : "FICHE_VALIDE") << "\n";
    return 0;
}
