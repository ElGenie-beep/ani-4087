#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    int N = 0;
    if (!(std::cin >> N)) N = 0;
    std::vector<std::string> noms(N);
    std::vector<long long> px(N);
    std::map<std::string, long long> pixels;
    for (int i = 0; i < N; i++) {
        std::cin >> noms[i] >> px[i];
        pixels[noms[i]] = px[i];
    }
    int M = 0;
    std::cin >> M;
    std::vector<std::string> mn(M);
    std::vector<long long> mm(M);
    for (int i = 0; i < M; i++) std::cin >> mn[i] >> mm[i];
    if (M == 0) {
        std::cout << "ECHELLE INCONNUE\n";
        return 0;
    }
    long long p0 = pixels[mn[0]], m0 = mm[0];
    std::map<std::string, long long> longueur;
    for (int i = 0; i < N; i++) {
        longueur[noms[i]] = (2 * px[i] * m0 + p0) / (2 * p0);
        std::cout << noms[i] << " " << longueur[noms[i]] << "\n";
    }
    bool douteuse = false;
    for (int i = 1; i < M; i++) {
        long long est = longueur[mn[i]], mes = mm[i];
        long long e = (2000 * std::llabs(est - mes) + mes) / (2 * mes);
        std::cout << "CONTROLE " << mn[i] << " " << est << " " << mes << " ECART " << e / 10 << "." << e % 10 << "\n";
        if (e > 50) douteuse = true;
    }
    if (M == 1) std::cout << "ECHELLE NON_CONTROLEE\n";
    else std::cout << "ECHELLE " << (douteuse ? "DOUTEUSE" : "FIABLE") << "\n";
    return 0;
}

//Resultat execution
//PORTE 2100
//MUR 10500
//PLAFOND 3150
//FENETRE 1400
//CONTROLE MUR 10500 10600 ECART 0.9
//ECHELLE FIABLE
