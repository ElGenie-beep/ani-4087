#include <algorithm>
#include <iostream>
#include <string>

int main() {
    int N = 0;
    if (!(std::cin >> N)) N = 0;
    std::string meilleur = "AUCUN";
    long long meilleurGain = -1;
    for (int i = 0; i < N; i++) {
        std::string nom;
        long long o, c, p, f, g;
        std::cin >> nom >> o >> c >> p >> f >> g;
        long long cpu2 = p + 2 * o * c, cpu1 = p + o * c;
        long long gpu = f + 2 * g;
        long long m2 = std::max(cpu2, gpu), m1 = std::max(cpu1, gpu);
        long long h = m2 - m1;
        long long q = (200 * h + m2) / (2 * m2);
        const char *limite = cpu2 > gpu ? "PROCESSEUR" : (cpu2 < gpu ? "CARTE" : "EGAL");
        std::cout << nom << " DEUX_PASSES ORDRES " << 2 * o << " CPU " << cpu2 << " GPU " << gpu << " IMAGE " << m2 << "\n";
        std::cout << nom << " UNE_PASSE ORDRES " << o << " CPU " << cpu1 << " GPU " << gpu << " IMAGE " << m1 << "\n";
        std::cout << nom << " GAIN " << h << " POURCENT " << q << " LIMITE " << limite << "\n";
        if (h > meilleurGain) { meilleurGain = h; meilleur = nom; }
    }
    std::cout << "MEILLEUR_GAIN " << meilleur << "\n";
    return 0;
}
//Resultat execution
//LEGERE DEUX_PASSES ORDRES 800 CPU 9000 GPU 4000 IMAGE 9000
//LEGERE UNE_PASSE ORDRES 400 CPU 5000 GPU 4000 IMAGE 5000
//LEGERE GAIN 4000 POURCENT 44 LIMITE PROCESSEUR
//LOURDE DEUX_PASSES ORDRES 200 CPU 3000 GPU 9400 IMAGE 9400
//LOURDE UNE_PASSE ORDRES 100 CPU 2000 GPU 9400 IMAGE 9400
//LOURDE GAIN 0 POURCENT 0 LIMITE CARTE
//MIXTE DEUX_PASSES ORDRES 600 CPU 7000 GPU 6000 IMAGE 7000
//MIXTE UNE_PASSE ORDRES 300 CPU 4000 GPU 6000 IMAGE 6000
//MIXTE GAIN 1000 POURCENT 14 LIMITE PROCESSEUR
//MEILLEUR_GAIN LEGERE
