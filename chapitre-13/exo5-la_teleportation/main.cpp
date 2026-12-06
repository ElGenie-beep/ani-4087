#include <iostream>

int main() {
    long long taille = 0;  // la salle va de -L à L en x et en z
    std::cin >> taille;

    long long posX = 0, posZ = 0;  // position de l'utilisateur au sol
    std::cin >> posX >> posZ;

    long long n = 0;
    std::cin >> n;

    bool tenue = false;     // la gâchette était-elle tenue à l'image précédente ?
    bool valide = false;    // le dernier point visé est-il valide ?
    long long viseX = 0, viseZ = 0;  // dernier point visé (à la dernière image tenue)
    long long sauts = 0;

    for (long long i = 1; i <= n; ++i) {
        long long g = 0, ox = 0, oy = 0, oz = 0, dx = 0, dy = 0, dz = 0;
        std::cin >> g >> ox >> oy >> oz >> dx >> dy >> dz;

        if (g == 1) {
            valide = false;
            if (dy >= 0) {
                // le rayon ne descend pas : il ne touche pas le sol
                std::cout << i << " VISE HORS\n";
            } else {
                // la division se fait à la fin, tronquée vers zéro
                const long long x = ox + (dx * oy) / (-dy);
                const long long z = oz + (dz * oy) / (-dy);
                if (x >= -taille && x <= taille && z >= -taille && z <= taille) {
                    valide = true;
                    viseX = x;
                    viseZ = z;
                    std::cout << i << " VISE " << x << " " << z << "\n";
                } else {
                    std::cout << i << " VISE HORS\n";
                }
            }
            tenue = true;
        } else {
            if (tenue) {
                // relâchement : seul compte ce qu'on visait à la dernière image tenue
                if (valide) {
                    posX = viseX;
                    posZ = viseZ;
                    ++sauts;
                    std::cout << i << " SAUT " << posX << " " << posZ << "\n";
                } else {
                    std::cout << i << " ANNULE\n";
                }
            }
            tenue = false;
        }
    }

    std::cout << "POSITION " << posX << " " << posZ << "\n";
    std::cout << "SAUTS " << sauts << "\n";
    return 0;
}

//Resultat execution
//1 VISE 200 -1500
//2 VISE 560 -1500
//3 SAUT 560 -1500
//4 VISE HORS
//5 ANNULE
//POSITION 560 -1500
//SAUTS 1
