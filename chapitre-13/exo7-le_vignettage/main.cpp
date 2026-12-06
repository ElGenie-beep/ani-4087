#include <iostream>

int main() {
    long long vmax = 0;  // vitesse de pleine fermeture, en mm par seconde
    long long f = 0;     // fermeture maximale, en millièmes
    long long pf = 0;    // gain maximal par image, en millièmes
    long long po = 0;    // perte maximale par image, en millièmes
    long long hz = 0;    // images par seconde
    long long n = 0;     // nombre d'images
    std::cin >> vmax >> f >> pf >> po >> hz >> n;

    long long c = 0;        // fermeture courante
    long long maximum = 0;  // plus grande fermeture atteinte
    long long assombries = 0;

    for (long long i = 1; i <= n; ++i) {
        long long vitesse = 0;
        std::cin >> vitesse;
        if (vitesse > vmax) vitesse = vmax;  // plus vite que vmax compte comme vmax

        const long long cible = f * vitesse / vmax;  // tronquée

        if (cible > c) {
            c += pf;
            if (c > cible) c = cible;  // sans dépasser la cible
        } else if (cible < c) {
            c -= po;
            if (c < cible) c = cible;  // sans passer sous la cible
        }

        if (c > maximum) maximum = c;
        if (c > 0) ++assombries;

        std::cout << i << " " << cible << " " << c << "\n";
    }

    // nombre d'images pour aller de 0 à F, arrondi à l'entier supérieur
    const long long nf = (f + pf - 1) / pf;
    const long long no = (f + po - 1) / po;

    std::cout << "FERMETURE " << nf << " IMAGES " << nf * 1000 / hz << " MS\n";
    std::cout << "OUVERTURE " << no << " IMAGES " << no * 1000 / hz << " MS\n";
    std::cout << "MAX " << maximum << " IMAGES_ASSOMBRIES " << assombries << "\n";
    return 0;
}

//resultat execution
//1 0 0
//2 600 40
//3 600 80
//4 600 120
//5 600 160
//6 600 200
//7 600 240
//8 300 280
//9 0 255
//10 0 230
//FERMETURE 15 IMAGES 208 MS
//OUVERTURE 24 IMAGES 333 MS
//MAX 280 IMAGES_ASSOMBRIES 9
