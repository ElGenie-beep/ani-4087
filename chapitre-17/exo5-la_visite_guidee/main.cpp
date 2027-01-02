#include <deque>
#include <iostream>
#include <string>
#include <vector>

struct Zone {
    std::string nom;
    long long x, z, r, d;
    bool arme;
    bool dedansAvant;
};

int main() {
    int Z = 0;
    long long M = 0;
    std::cin >> Z >> M;
    std::vector<Zone> zones(Z);
    for (int i = 0; i < Z; i++) {
        std::cin >> zones[i].nom >> zones[i].x >> zones[i].z >> zones[i].r >> zones[i].d;
        zones[i].arme = true;
        zones[i].dedansAvant = false;
    }
    int N = 0;
    if (!(std::cin >> N)) N = 0;
    std::deque<int> file;
    int joue = -1;
    long long fin = 0;
    int declenches = 0, sansMarge = 0;
    for (int k = 0; k < N; k++) {
        long long t, x, z;
        std::cin >> t >> x >> z;
        if (joue >= 0 && fin <= t) {
            std::cout << t << " FIN " << zones[joue].nom << "\n";
            joue = -1;
        }
        if (joue < 0 && !file.empty()) {
            joue = file.front();
            file.pop_front();
            fin = t + zones[joue].d;
            std::cout << t << " DEBUT " << zones[joue].nom << "\n";
        }
        for (int i = 0; i < Z; i++) {
            Zone &zn = zones[i];
            long long dx = x - zn.x, dz = z - zn.z;
            long long d2 = dx * dx + dz * dz;
            bool dedans = d2 <= zn.r * zn.r;
            bool loin = d2 > (zn.r + M) * (zn.r + M);
            if (dedans && !zn.dedansAvant) sansMarge++;
            zn.dedansAvant = dedans;
            if (zn.arme && dedans) {
                zn.arme = false;
                declenches++;
                if (joue < 0) {
                    joue = i;
                    fin = t + zn.d;
                    std::cout << t << " DEBUT " << zn.nom << "\n";
                } else {
                    file.push_back(i);
                    std::cout << t << " ATTENTE " << zn.nom << "\n";
                }
            } else if (!zn.arme && loin) {
                zn.arme = true;
            }
        }
    }
    std::cout << "DECLENCHES " << declenches << " SANS_MARGE " << sansMarge << " EN_ATTENTE " << file.size() << "\n";
    return 0;
}
//Resultat execution
//1000 DEBUT PORTE
//4000 FIN PORTE
//4000 DEBUT FRESQUE
//5000 ATTENTE PORTE
//6000 FIN FRESQUE
//6000 DEBUT PORTE
//6000 ATTENTE FRESQUE
//DECLENCHES 4 SANS_MARGE 5 EN_ATTENTE 1
