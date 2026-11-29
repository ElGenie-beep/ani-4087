#include <iostream>
#include <string>
#include <vector>

int main() {
    int n = 0;  // nombre de tâches d'une trame
    std::cin >> n;

    long long mono = 0;    // coût d'une image pour un seul oeil
    long long stereo = 0;  // coût d'une stéréo bien écrite
    std::vector<std::string> doublent;  // noms des tâches V, dans l'ordre de l'entrée

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long cout_ = 0;  // coût pour un oeil, en microsecondes
        std::string p;        // V ou U
        std::cin >> nom >> cout_ >> p;

        mono += cout_;
        if (p == "V") {
            // dépend du point de vue : une fois par oeil, donc deux fois
            stereo += 2 * cout_;
            doublent.push_back(nom);  // même si elle ne coûte rien, elle double
        } else {
            // se fait une seule fois par trame
            stereo += cout_;
        }
    }

    std::cout << "MONO " << mono << "\n";
    std::cout << "STEREO " << stereo << "\n";

    if (mono == 0) {
        std::cout << "RAPPORT AUCUN\n";
    } else {
        // RAPPORT = STEREO * 100 / MONO, division tronquée.
        // Avec de très grands coûts, STEREO * 100 pourrait dépasser 64 bits.
        // On découpe donc : stereo = q * mono + r, d'où
        //   stereo * 100 / mono = q * 100 + (r * 100) / mono
        // et on calcule (r * 100) / mono en ajoutant r cent fois, en retranchant
        // mono dès qu'on la dépasse : le reste ne dépasse jamais 2 * mono.
        const unsigned long long m = static_cast<unsigned long long>(mono);
        const unsigned long long q = static_cast<unsigned long long>(stereo) / m;
        const unsigned long long r = static_cast<unsigned long long>(stereo) % m;

        unsigned long long reste = 0;
        unsigned long long partie = 0;
        for (int i = 0; i < 100; ++i) {
            reste += r;
            if (reste >= m) {
                reste -= m;
                ++partie;
            }
        }
        std::cout << "RAPPORT " << (q * 100 + partie) << "\n";
    }

    // Une stéréo naïve met toute la trame dans la boucle des yeux : 2 x MONO
    const long long naif = 2 * mono;
    std::cout << "NAIF " << naif << "\n";
    std::cout << "ECONOMIE " << (naif - stereo) << "\n";

    // Les noms des tâches qui doublent, séparés par une espace, sans espace en fin
    std::cout << "DOUBLENT";
    if (doublent.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& nom : doublent) {
            std::cout << " " << nom;
        }
    }
    std::cout << "\n";
    return 0;
}

 //Resultat execution
 //MONO 8200
 //STEREO 12700
 //RAPPORT 154
 //NAIF 16400
 //ECONOMIE 3700
 //DOUBLENT pixels ordres

