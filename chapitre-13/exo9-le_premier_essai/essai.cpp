#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// Le risque d'un genre de mouvement
std::string risque(const std::string& genre) {
    if (genre == "TETE" || genre == "MARCHE") return "NUL";
    if (genre == "CONSTANTE") return "FAIBLE";
    if (genre == "ACCELERE" || genre == "VERTICAL") return "FORT";
    return "TRES_FORT";  // ROTATION et SUBI
}

struct Segment {
    long long debut;
    long long fin;
    std::string genre;
    std::string risque;
};

int main() {
    long long duree = 0;  // durée de l'essai, en secondes
    long long n = 0;      // nombre d'événements du journal
    std::cin >> duree >> n;

    std::vector<Segment> segments;
    bool signeTrouve = false;
    long long premierSigne = 0;
    std::string genreSigne;

    for (long long i = 0; i < n; ++i) {
        long long t = 0;
        std::string type, genre;
        std::cin >> t >> type >> genre;

        if (type == "MOUVEMENT") {
            // un nouveau mouvement ferme le segment précédent
            if (!segments.empty()) {
                segments.back().fin = t;
            }
            segments.push_back(Segment{t, duree, genre, risque(genre)});
        } else if (type == "SIGNE" && !signeTrouve) {
            signeTrouve = true;
            premierSigne = t;
            genreSigne = genre;
        }
    }

    if (segments.empty()) {
        std::cout << "SEGMENT AUCUN\n";
    } else {
        for (const Segment& s : segments) {
            std::cout << "SEGMENT " << s.debut << " " << s.fin << " " << s.genre << " " << s.risque << "\n";
        }
    }

    if (signeTrouve) {
        std::cout << "PREMIER_SIGNE " << premierSigne << " " << genreSigne << "\n";
    } else {
        std::cout << "PREMIER_SIGNE AUCUN\n";
    }

    // l'arrêt : l'instant du premier signe, ou T s'il n'y en a aucun
    const long long arret = signeTrouve ? premierSigne : duree;
    std::cout << "ARRET " << arret << "\n";

    // le conflit : secondes passées en segments FORT ou TRES_FORT avant l'arrêt
    long long conflit = 0;
    for (const Segment& s : segments) {
        if (s.risque == "FORT" || s.risque == "TRES_FORT") {
            const long long fin = std::min(s.fin, arret);
            if (fin > s.debut) {
                conflit += fin - s.debut;
            }
        }
    }
    std::cout << "CONFLIT " << conflit << "\n";
    std::cout << "DE_TROP " << duree - arret << "\n";
    return 0;
}
