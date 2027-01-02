#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

int main() {
    long long D = 0, A = 0, R = 0, L = 0;
    int P = 0;
    if (!(std::cin >> D >> A >> R >> L >> P)) return 0;
    int penibles = 0;
    for (int k = 0; k < P; k++) {
        std::string nom;
        int N = 0;
        std::cin >> nom >> N;
        std::vector<long long> v(N), rot(N);
        for (int i = 0; i < N; i++) std::cin >> v[i];
        for (int i = 0; i < N; i++) std::cin >> rot[i];
        long long conflit = 0, accelere = 0, tourne = 0, suite = 0, plusLong = 0;
        for (int i = 0; i < N; i++) {
            bool acc = i >= 1 && std::llabs(v[i] - v[i - 1]) * 1000 > A * D;
            bool tour = std::llabs(rot[i]) > R;
            if (acc) accelere++;
            if (tour) tourne++;
            if (acc || tour) {
                conflit++;
                suite++;
                if (suite > plusLong) plusLong = suite;
            } else {
                suite = 0;
            }
        }
        bool penible = plusLong * D > L;
        if (penible) penibles++;
        std::cout << nom << " CONFLIT " << conflit * D << " PLUS_LONG " << plusLong * D << " ACCELERE " << accelere
                  << " TOURNE " << tourne << " VERDICT " << (penible ? "PENIBLE" : "SUPPORTABLE") << "\n";
    }
    std::cout << "PENIBLES " << penibles << " SUR " << P << "\n";
    return 0;
}
