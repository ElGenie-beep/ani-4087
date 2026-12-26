#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Appareil { std::string serie, etat, abi; };

static std::string normalise(std::string s) {
    for (char &c : s) {
        if (c == '\\') c = '/';
        else if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    while (!s.empty() && s.back() == '/') s.pop_back();
    return s;
}

int main() {
    int S = 0;
    if (!(std::cin >> S)) S = 0;
    if (S == 0) { std::cout << "AUCUN\n"; return 0; }
    for (int s = 1; s <= S; s++) {
        std::string config, depot, cle, journal, mode;
        int D = 0;
        std::cin >> config >> depot >> cle >> journal >> D;
        std::vector<Appareil> apps(D > 0 ? D : 0);
        for (int i = 0; i < D; i++) std::cin >> apps[i].serie >> apps[i].etat >> apps[i].abi;
        std::cin >> mode;
        int codes[4] = {0, 0, 0, 0};
        if (mode == "POUR_DE_VRAI") for (int i = 0; i < 4; i++) std::cin >> codes[i];

        const std::string p = std::to_string(s) + " ";
        if (config != "Release") { std::cout << p << "ARRET CONFIGURATION\n"; continue; }
        std::cout << p << "OK CONFIGURATION\n";
        if (cle == "AUCUNE") { std::cout << p << "ARRET CLE_ABSENTE\n"; continue; }
        std::string cn = normalise(cle), dn = normalise(depot) + "/";
        if (cn.compare(0, dn.size(), dn) == 0) { std::cout << p << "ARRET CLE_DANS_LE_DEPOT\n"; continue; }
        std::cout << p << "OK CLE\n";
        std::cout << p << (journal == "OUI" ? "OK JOURNAL\n" : "REMARQUE JOURNAL\n");
        std::vector<Appareil> prets;
        bool nonAutorise = false, horsLigne = false;
        for (const Appareil &a : apps) {
            if (a.etat == "device") prets.push_back(a);
            else if (a.etat == "unauthorized") nonAutorise = true;
            else if (a.etat == "offline") horsLigne = true;
        }
        if (!prets.empty()) std::cout << p << "OK APPAREILS " << prets.size() << "\n";
        else {
            std::cout << p << "ARRET " << (nonAutorise ? "NON_AUTORISE" : horsLigne ? "HORS_LIGNE" : "AUCUN_APPAREIL") << "\n";
            continue;
        }
        bool melange = false;
        for (const Appareil &a : prets) if (a.abi != prets[0].abi) melange = true;
        if (melange) { std::cout << p << "ARRET ABI_MELANGEES\n"; continue; }
        std::cout << p << "OK ABI " << prets[0].abi << "\n";
        std::cout << p << "TOUT_PASSE\n";
        if (mode != "POUR_DE_VRAI") { std::cout << p << "RIEN_FAIT\n"; continue; }
        const char *etapes[4] = {"CONSTRUIRE", "EMPAQUETER", "SIGNER", "INSTALLER"};
        bool echec = false;
        for (int i = 0; i < 4; i++) {
            if (codes[i] == 0) std::cout << p << "FAIT " << etapes[i] << "\n";
            else { std::cout << p << "ECHEC " << etapes[i] << "\n"; echec = true; break; }
        }
        if (!echec) std::cout << p << "LIVRE\n";
    }
    return 0;
}

//RESULTAT EXECUTION
//1 ARRET CONFIGURATION
//2 OK CONFIGURATION
//2 ARRET CLE_DANS_LE_DEPOT
//3 OK CONFIGURATION
//3 OK CLE
//3 REMARQUE JOURNAL
//3 OK APPAREILS 1
//3 OK ABI arm64-v8a
//3 TOUT_PASSE
//3 FAIT CONSTRUIRE
//3 FAIT EMPAQUETER
//3 ECHEC SIGNER
