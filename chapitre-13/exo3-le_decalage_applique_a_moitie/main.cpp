#include <iostream>
#include <string>
#include <vector>

struct Vue {
    long long x, y, z;
};

bool memeVue(const Vue& a, const Vue& b) {
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

int main() {
    long long n = 0;  // nombre de pas
    std::cin >> n;

    // le décalage est la somme des pas, il ne touche jamais la hauteur
    long long ox = 0, oz = 0;
    for (long long i = 0; i < n; ++i) {
        long long dx = 0, dz = 0;
        std::cin >> dx >> dz;
        ox += dx;
        oz += dz;
    }

    long long tx = 0, ty = 0, tz = 0;  // position suivie de la tête
    std::cin >> tx >> ty >> tz;

    long long m = 0;  // nombre d'objets
    std::cin >> m;

    std::cout << "DECALAGE " << ox << " " << oz << "\n";

    if (m == 0) {
        std::cout << "AUCUN OBJET\n";
        return 0;
    }

    // la caméra est décalée dans les deux versions
    const long long camX = tx + ox;
    const long long camY = ty;
    const long long camZ = tz + oz;

    std::vector<std::string> decroches;

    for (long long i = 0; i < m; ++i) {
        std::string nom, type;
        long long x = 0, y = 0, z = 0;
        std::cin >> nom >> type >> x >> y >> z;

        Vue juste{}, moitie{};
        if (type == "S") {
            // objet suivi : décalé dans la version juste, resté en place à moitié
            juste = Vue{(x + ox) - camX, y - camY, (z + oz) - camZ};
            moitie = Vue{x - camX, y - camY, z - camZ};
        } else {
            // décor : jamais décalé
            juste = Vue{x - camX, y - camY, z - camZ};
            moitie = juste;
        }

        std::cout << nom << " JUSTE " << juste.x << " " << juste.y << " " << juste.z
                  << " MOITIE " << moitie.x << " " << moitie.y << " " << moitie.z << "\n";

        if (!memeVue(juste, moitie)) {
            decroches.push_back(nom);
        }
    }

    std::cout << "DECROCHES";
    if (decroches.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& nom : decroches) {
            std::cout << " " << nom;
        }
    }
    std::cout << "\n";
    return 0;
}

 // resultat execution
//DECALAGE 300 -1000
//main_gauche JUSTE -200 -500 -300 MOITIE -500 -500 700
//main_droite JUSTE 250 -550 -350 MOITIE -50 -550 650
//tasse JUSTE 250 -600 -450 MOITIE -50 -600 550
//table JUSTE -300 -850 -500 MOITIE -300 -850 -500
//DECROCHES main_gauche main_droite tasse
