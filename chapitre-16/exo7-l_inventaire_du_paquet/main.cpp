#include <iostream>
#include <string>
#include <vector>

int main() {
    int N = 0;
    if (!(std::cin >> N)) N = 0;
    long long total = 0, gain = 0;
    int listes = 0;
    for (int i = 0; i < N; i++) {
        std::string chemin, type;
        long long octets = 0;
        if (!(std::cin >> chemin >> octets >> type)) break;
        long long livree = 0, employee = 0;
        std::string config;
        if (type == "TEXTURE") std::cin >> livree >> employee;
        else if (type == "EXECUTABLE") std::cin >> config;
        total += octets;
        if (octets <= 102400) continue;
        listes++;
        std::string verdict;
        if (type == "TEXTURE") {
            if (livree > employee) {
                long long rapport = livree / employee;
                long long r = rapport * rapport;
                verdict = "REDUIRE " + std::to_string(r);
                gain += octets - octets / r;
            } else verdict = "NECESSAIRE";
        } else if (type == "EXECUTABLE") {
            verdict = (config == "Release") ? "NECESSAIRE" : "REFAIRE_EN_RELEASE";
        } else verdict = "A_JUSTIFIER";
        std::cout << chemin << " " << octets << " " << verdict << "\n";
    }
    if (listes == 0) std::cout << "AUCUN\n";
    std::cout << "TOTAL " << total << "\n";
    std::cout << "GAIN " << gain << "\n";
    std::cout << "APRES " << (total - gain) << "\n";
    return 0;
}

//RESULTAT EXECUTION
//lib/arm64-v8a/libMaSalle.so 9437184 REFAIRE_EN_RELEASE
//assets/textures/mur.png 16777216 REDUIRE 16
//assets/textures/sol.png 1048576 NECESSAIRE
//assets/sons/pas.wav 524288
//TOTAL 27789312
//GAIN 15728640
//APRES 12060672
