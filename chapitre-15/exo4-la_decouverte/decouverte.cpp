#include <cstdio>
#include <string>
#include <vector>

struct Hote {
    std::string ip;
    std::string code;
    long long derniere;
};

int main() {
    long long T;
    int N;
    if (std::scanf("%lld", &T) != 1) return 0;
    if (std::scanf("%d", &N) != 1) N = 0;
    std::vector<Hote> hotes;
    int arrivees = 0, partis = 0;
    for (int i = 0; i < N; i++) {
        long long t;
        char mot[32];
        if (std::scanf("%lld %31s", &t, mot) != 2) break;
        std::string type = mot;
        char ip[64] = "", code[64] = "";
        if (type == "BALISE") {
            if (std::scanf("%63s %63s", ip, code) != 2) break;
        }
        // retrait des hotes silencieux, dans l'ordre de la liste
        std::vector<Hote> restants;
        for (size_t h = 0; h < hotes.size(); h++) {
            if (t - hotes[h].derniere > T) {
                std::printf("%lld PARTI %s %s\n", t, hotes[h].ip.c_str(), hotes[h].code.c_str());
                partis++;
            } else {
                restants.push_back(hotes[h]);
            }
        }
        hotes = restants;
        if (type == "BALISE") {
            bool connu = false;
            for (size_t h = 0; h < hotes.size(); h++) {
                if (hotes[h].ip == ip && hotes[h].code == code) {
                    hotes[h].derniere = t;
                    connu = true;
                    break;
                }
            }
            if (!connu) {
                Hote nouveau;
                nouveau.ip = ip;
                nouveau.code = code;
                nouveau.derniere = t;
                hotes.push_back(nouveau);
                arrivees++;
            }
        } else {
            if (hotes.empty()) {
                std::printf("%lld VIDE\n", t);
            } else {
                for (size_t h = 0; h < hotes.size(); h++)
                    std::printf("%lld HOTE %s %s %lld\n", t, hotes[h].ip.c_str(), hotes[h].code.c_str(), t - hotes[h].derniere);
            }
        }
    }
    std::printf("ARRIVEES %d PARTIS %d\n", arrivees, partis);
    return 0;
}
