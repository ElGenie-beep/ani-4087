#include <cstdlib>
#include <iostream>

int main() {
    long long v = 0;  // vitesse, en mm par seconde
    long long b = 0;  // plus grand pas accepté, en ms
    long long d = 0;  // pas de remplacement, en ms
    std::cin >> v >> b >> d;

    long long t0 = 0;  // instant du départ, en ms
    long long n = 0;   // nombre d'images
    std::cin >> t0 >> n;

    if (n == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    long long distSans = 0, distAvec = 0;   // en micromètres
    long long sautSans = 0, sautAvec = 0;   // plus grande valeur absolue
    long long imageSans = 0, imageAvec = 0;  // première image qui atteint ce saut
    long long remplaces = 0;

    long long precedent = t0;  // le premier pas se calcule depuis t0
    for (long long i = 1; i <= n; ++i) {
        long long t = 0, p = 0;
        std::cin >> t >> p;

        const long long pas = t - precedent;  // négatif si l'horloge recule
        precedent = t;

        // sans borne
        const long long depSans = v * pas * p;
        distSans += depSans;
        if (std::llabs(depSans) > sautSans) {
            sautSans = std::llabs(depSans);
            imageSans = i;
        }

        // avec borne : un pas négatif ou plus grand que B est remplacé par D
        long long pasBorne = pas;
        if (pas < 0 || pas > b) {
            pasBorne = d;
            ++remplaces;  // compté même si le manche n'est pas poussé
        }
        const long long depAvec = v * pasBorne * p;
        distAvec += depAvec;
        if (std::llabs(depAvec) > sautAvec) {
            sautAvec = std::llabs(depAvec);
            imageAvec = i;
        }
    }

    std::cout << "SANS_BORNE DISTANCE " << distSans << " SAUT " << sautSans << " IMAGE ";
    if (sautSans == 0) std::cout << "AUCUNE"; else std::cout << imageSans;
    std::cout << "\n";

    std::cout << "AVEC_BORNE DISTANCE " << distAvec << " SAUT " << sautAvec << " IMAGE ";
    if (sautAvec == 0) std::cout << "AUCUNE"; else std::cout << imageAvec;
    std::cout << "\n";

    std::cout << "REMPLACES " << remplaces << "\n";
    return 0;
}

 //Resultat execution
//SANS_BORNE DISTANCE 7640000 SAUT 7500000 IMAGE 4
//AVEC_BORNE DISTANCE 210000 SAUT 70000 IMAGE 4
//REMPLACES 1
