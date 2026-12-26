#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

static bool lireNombre(const std::string &s, double &v) {
    if (s.empty()) return false;
    char *fin = nullptr;
    v = std::strtod(s.c_str(), &fin);
    return *fin == '\0' && std::isfinite(v);
}

static bool lireEntier(const std::string &s, long long &v) {
    if (s.empty()) return false;
    size_t debut = (s[0] == '-' || s[0] == '+') ? 1 : 0;
    if (debut >= s.size()) return false;
    for (size_t i = debut; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9') return false;
    v = std::strtoll(s.c_str(), nullptr, 10);
    return true;
}

static std::vector<std::string> mots(const std::string &ligne) {
    std::istringstream flux(ligne);
    std::vector<std::string> m;
    std::string w;
    while (flux >> w) m.push_back(w);
    return m;
}

int main() {
    std::string ligne;
    if (!std::getline(std::cin, ligne)) ligne.clear();
    if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
    std::vector<std::string> h = mots(ligne);
    long long prochain = 0;
    if (h.size() != 4 || h[0] != "lieu" || !lireEntier(h[3], prochain) || prochain <= 0) {
        std::cout << "REFUS ENTETE\nLIEU_PRECEDENT_GARDE\n";
        return 0;
    }
    long long version = 0;
    if (!lireEntier(h[2], version) || version != 1) {
        std::cout << "REFUS VERSION\nLIEU_PRECEDENT_GARDE\n";
        return 0;
    }
    std::set<long long> ids;
    long long plusGrand = 0;
    int charges = 0, ignores = 0, corriges = 0;
    int k = 1;
    while (std::getline(std::cin, ligne)) {
        k++;
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
        std::vector<std::string> m = mots(ligne);
        const char *raison = nullptr;
        long long id = 0;
        double nb[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};  // px py pz qx qy qz qw sx sy sz
        if (m.size() != 13 || m[0] != "element") {
            raison = "TRONQUEE";
        } else {
            bool ok = lireEntier(m[1], id) && id > 0;
            for (int i = 0; i < 10 && ok; i++) ok = lireNombre(m[3 + i], nb[i]);
            if (!ok) raison = "TRONQUEE";
        }
        if (!raison && m[2] != "cube" && m[2] != "plan" && m[2] != "sphere") raison = "FORME";
        if (!raison && ids.count(id)) raison = "DOUBLON";
        if (!raison && (nb[7] <= 0 || nb[8] <= 0 || nb[9] <= 0)) raison = "TAILLE";
        double n = 0.0;
        if (!raison) {
            n = std::sqrt(nb[3] * nb[3] + nb[4] * nb[4] + nb[5] * nb[5] + nb[6] * nb[6]);
            if (n < 0.000001) raison = "ORIENTATION";
        }
        if (raison) {
            std::printf("%d IGNOREE %s\n", k, raison);
            ignores++;
            continue;
        }
        ids.insert(id);
        if (id > plusGrand) plusGrand = id;
        charges++;
        if (std::fabs(n - 1.0) > 0.001) {
            corriges++;
            std::printf("%d CORRIGEE %.4f %.4f %.4f %.4f\n", k, nb[3] / n, nb[4] / n, nb[5] / n, nb[6] / n);
        } else {
            std::printf("%d OK\n", k);
        }
    }
    long long p = prochain > plusGrand + 1 ? prochain : plusGrand + 1;
    std::printf("CHARGES %d IGNORES %d CORRIGES %d\n", charges, ignores, corriges);
    std::printf("PROCHAIN %lld\n", p);
    return 0;
}
