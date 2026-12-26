#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Mur {
    int id;
    long long x1, z1, x2, z2;
};

int main() {
    int N = 0;
    if (!(std::cin >> N)) N = 0;
    if (N == 0) { std::cout << "AUCUN\n"; return 0; }
    std::vector<Mur> faites, defaites;
    int prochain = 1;
    int precedent = 0;
    long long debutX = 0, debutZ = 0, courantX = 0, courantZ = 0;
    for (int t = 1; t <= N; t++) {
        std::string mot;
        if (!(std::cin >> mot)) break;
        std::string phase;
        if (mot == "ANNULER") {
            if (faites.empty()) phase = "REFUSE";
            else { defaites.push_back(faites.back()); faites.pop_back(); phase = "ANNULE"; }
        } else if (mot == "REFAIRE") {
            if (defaites.empty()) phase = "REFUSE";
            else { faites.push_back(defaites.back()); defaites.pop_back(); phase = "REFAIT"; }
        } else {
            int b = std::stoi(mot);
            long long x = 0, z = 0;
            std::cin >> x >> z;
            if (b == 1 && precedent == 0) {
                debutX = x; debutZ = z; courantX = x; courantZ = z;
                phase = "DEBUT";
            } else if (b == 1) {
                courantX = x; courantZ = z;
                phase = "APERCU";
            } else if (precedent == 1) {
                long long dx = courantX - debutX, dz = courantZ - debutZ;
                if (dx * dx + dz * dz < 100) phase = "TROP_COURT";
                else {
                    Mur m = {prochain++, debutX, debutZ, courantX, courantZ};
                    faites.push_back(m);
                    defaites.clear();
                    phase = "POSE";
                }
            } else phase = "VISEE";
            precedent = b;
        }
        std::cout << t << " " << phase << " " << faites.size() << " " << faites.size() << " " << defaites.size() << "\n";
    }
    std::vector<Mur> lieu = faites;
    std::sort(lieu.begin(), lieu.end(), [](const Mur &a, const Mur &b) { return a.id < b.id; });
    if (lieu.empty()) std::cout << "AUCUN\n";
    else for (const Mur &m : lieu)
        std::cout << "MUR " << m.id << " " << m.x1 << " " << m.z1 << " " << m.x2 << " " << m.z2 << "\n";
    return 0;
}

//Resultat execution
//1 VISEE 0 0 0
//2 DEBUT 0 0 0
//3 APERCU 0 0 0
//4 APERCU 0 0 0
//5 POSE 1 1 0
//6 DEBUT 1 1 0
//7 APERCU 1 1 0
//8 POSE 2 2 0
//9 ANNULE 1 1 1
//10 DEBUT 1 1 1
//11 APERCU 1 1 1
//12 POSE 2 2 0
//13 REFUSE 2 2 0
//MUR 1 0 0 400 0
//MUR 3 0 0 0 300
