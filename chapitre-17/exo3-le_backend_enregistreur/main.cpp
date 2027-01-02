#include <iostream>
#include <vector>

static long long angle(long long V, long long ecoule) {
    long long a = V * ecoule / 100;
    return a > 900 ? 900 : a;
}

static void ecrire(long long dixiemes) {
    std::cout << dixiemes / 10 << "." << dixiemes % 10;
}

int main() {
    long long V = 0;
    int N = 0;
    if (!(std::cin >> V >> N)) N = 0;
    std::vector<long long> t(N), x(N), a(N), h(N);
    for (int i = 0; i < N; i++) std::cin >> t[i] >> x[i] >> a[i];
    for (int i = 0; i < N; i++) std::cin >> h[i];
    int ouverture = -1;
    int ecarts = 0, premier = 0;
    for (int i = 0; i < N; i++) {
        if (ouverture < 0 && a[i] == 1) ouverture = i;
        long long a1 = 0, a2 = 0;
        if (ouverture >= 0) {
            a1 = angle(V, t[i] - t[ouverture]);
            a2 = angle(V, h[i] - h[ouverture]);
        }
        std::cout << (i + 1) << " " << x[i] << " ENREGISTRE ";
        ecrire(a1);
        std::cout << " HORLOGE ";
        ecrire(a2);
        if (a1 == a2) std::cout << " EGAL\n";
        else {
            std::cout << " ECART\n";
            ecarts++;
            if (premier == 0) premier = i + 1;
        }
    }
    std::cout << "ECARTS " << ecarts << " SUR " << N << "\n";
    if (premier == 0) std::cout << "PREMIER_ECART AUCUN\n";
    else std::cout << "PREMIER_ECART " << premier << "\n";
    return 0;
}
//Resultat execution
//1 0 ENREGISTRE 0.0 HORLOGE 0.0 EGAL
//2 10 ENREGISTRE 0.0 HORLOGE 0.0 EGAL
//3 20 ENREGISTRE 1.8 HORLOGE 2.7 ECART
//4 30 ENREGISTRE 3.6 HORLOGE 5.4 ECART
//5 40 ENREGISTRE 5.4 HORLOGE 8.1 ECART
//6 50 ENREGISTRE 7.2 HORLOGE 10.8 ECART
//ECARTS 4 SUR 6
//PREMIER_ECART 3
