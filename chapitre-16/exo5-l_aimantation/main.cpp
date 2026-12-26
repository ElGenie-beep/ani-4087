#include <iostream>
#include <string>
#include <vector>

static long long aimante(long long v, long long pas) {
    long long a = v < 0 ? -v : v;
    long long reste = a % pas;
    long long base = a - reste;
    if (2 * reste >= pas) base += pas;       // égalité : on s'éloigne de zéro
    return v < 0 ? -base : base;
}

static long long racineEntiere(long long n) {
    long long r = 0;
    while ((r + 1) * (r + 1) <= n) {
        long long pas = 1;
        while ((r + pas * 2) * (r + pas * 2) <= n) pas *= 2;
        r += pas;
    }
    return r;
}

int main() {
    long long pas = 1;
    int N = 0;
    if (!(std::cin >> pas >> N)) {
        std::cout << "JOINTS 0 SUR 0\nFENTE_MAX 0\n";
        return 0;
    }
    std::vector<long long> c(static_cast<size_t>(N) * 4);
    for (int i = 0; i < N; i++) {
        std::string mode;
        std::cin >> mode;
        for (int j = 0; j < 4; j++) {
            long long v = 0;
            std::cin >> v;
            c[i * 4 + j] = (mode == "AIMANTE") ? aimante(v, pas) : v;
        }
        std::cout << (i + 1) << " " << c[i * 4] << " " << c[i * 4 + 1] << " " << c[i * 4 + 2] << " " << c[i * 4 + 3] << "\n";
    }
    int joints = 0;
    long long fenteMax = 0;
    for (int i = 0; i < N; i++) {
        int s = (i + 1) % N;
        long long ex = c[i * 4 + 2] - c[s * 4];
        long long ez = c[i * 4 + 3] - c[s * 4 + 1];
        if (ex == 0 && ez == 0) joints++;
        long long f = racineEntiere(ex * ex + ez * ez);
        if (f > fenteMax) fenteMax = f;
    }
    std::cout << "JOINTS " << joints << " SUR " << N << "\n";
    std::cout << "FENTE_MAX " << fenteMax << "\n";
    return 0;
}

//RESULTAT EXECUTION
//1 0 0 4000 0
//2 4000 0 4000 3000
//3 4000 3000 0 3000
//4 0 3000 0 0
//JOINTS 4 SUR 4
//FENTE_MAX 0
