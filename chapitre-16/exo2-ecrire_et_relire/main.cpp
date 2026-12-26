#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

int main() {
    int N = 0;
    if (!(std::cin >> N)) N = 0;
    std::vector<float> valeurs;
    for (int i = 0; i < N; i++) {
        std::string mot;
        if (!(std::cin >> mot)) break;
        valeurs.push_back(std::strtof(mot.c_str(), nullptr));
    }
    int perdus[2] = {0, 0};
    int differents[2] = {0, 0};
    const int chiffres[2] = {6, 9};
    for (size_t i = 0; i < valeurs.size(); i++) {
        float v = valeurs[i];
        std::string ligne = std::to_string(i + 1);
        for (int j = 0; j < 2; j++) {
            char t1[64], t2[64];
            std::snprintf(t1, sizeof(t1), "%.*g", chiffres[j], static_cast<double>(v));
            float r = std::strtof(t1, nullptr);
            std::snprintf(t2, sizeof(t2), "%.*g", chiffres[j], static_cast<double>(r));
            bool garde = (r == v);
            bool meme = (std::string(t1) == std::string(t2));
            if (!garde) perdus[j]++;
            if (!meme) differents[j]++;
            ligne += " ";
            ligne += t1;
            ligne += garde ? " GARDE" : " PERDU";
            ligne += meme ? " MEME" : " DIFFERENT";
        }
        std::cout << ligne << "\n";
    }
    std::cout << "SIX PERDUS " << perdus[0] << " DIFFERENTS " << differents[0] << "\n";
    std::cout << "NEUF PERDUS " << perdus[1] << " DIFFERENTS " << differents[1] << "\n";
    return 0;
}

//Resultat execution
//1 0.1 GARDE MEME 0.100000001 GARDE MEME
//2 1.25 GARDE MEME 1.25 GARDE MEME
//3 0.707107 PERDU MEME 0.707106769 GARDE MEME
//4 3.14159 PERDU MEME 3.14159274 GARDE MEME
//5 1234.57 PERDU MEME 1234.56775 GARDE MEME
//6 -2.33333 PERDU MEME -2.33333325 GARDE MEME
//SIX PERDUS 4 DIFFERENTS 0
//NEUF PERDUS 0 DIFFERENTS 0
