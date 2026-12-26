#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static bool estChiffre(char c) { return c >= '0' && c <= '9'; }
static bool estLettre(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }

static std::string retireCouleurs(const std::string &s) {
    std::string r;
    size_t i = 0;
    while (i < s.size()) {
        size_t debut = std::string::npos;
        if (s.compare(i, 3, "^[[") == 0) debut = i + 3;
        else if (s[i] == '\x1b' && i + 1 < s.size() && s[i + 1] == '[') debut = i + 2;
        if (debut != std::string::npos) {
            size_t j = debut;
            while (j < s.size() && (estChiffre(s[j]) || s[j] == ';')) j++;
            if (j < s.size() && s[j] == 'm') { i = j + 1; continue; }
        }
        r += s[i++];
    }
    return r;
}

static bool estSerie(const std::string &s) {
    size_t deuxPoints = s.find(':');
    std::string principal = s.substr(0, deuxPoints);
    bool alnum = false;
    for (char c : principal) {
        if (estLettre(c) || estChiffre(c)) alnum = true;
        else if (c != '.' && c != '_' && c != '-') return false;
    }
    if (deuxPoints != std::string::npos) {
        std::string port = s.substr(deuxPoints + 1);
        if (port.empty()) return false;
        for (char c : port) if (!estChiffre(c)) return false;
        alnum = true;
    }
    return alnum;
}

int main() {
    std::string ligne;
    bool entete = false;
    int n = 0, k = 0;
    bool nonAutorise = false, horsLigne = false;
    std::vector<std::string> prets, abiPrets;
    while (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
        std::istringstream flux(retireCouleurs(ligne));
        std::vector<std::string> champs;
        std::string w;
        while (flux >> w) champs.push_back(w);
        if (!entete) {
            if (!champs.empty() && champs[0] == "SERIAL") entete = true;
            continue;
        }
        if (champs.size() < 4 || !estSerie(champs[0])) continue;
        n++;
        const std::string &etat = champs[1];
        std::cout << n << " " << champs[0] << " " << etat << "\n";
        if (etat == "device") { k++; prets.push_back(champs[0]); abiPrets.push_back(champs.back()); }
        else if (etat == "unauthorized") nonAutorise = true;
        else if (etat == "offline") horsLigne = true;
    }
    std::cout << "APPAREILS " << n << " PRETS " << k << "\n";
    if (k == 0) {
        std::cout << (nonAutorise ? "NON_AUTORISE" : horsLigne ? "HORS_LIGNE" : "AUCUN") << "\n";
    } else {
        bool melange = false;
        for (const std::string &a : abiPrets) if (a != abiPrets[0]) melange = true;
        if (melange) std::cout << "ABI_MELANGEES\n";
        else std::cout << "CIBLE " << prets[0] << " " << abiPrets[0] << "\n";
    }
    return 0;
}

//RESULTAT EXECUTION
//1 RFCT701YSSM device
//APPAREILS 1 PRETS 1
//CIBLE RFCT701YSSM arm64-v8a
