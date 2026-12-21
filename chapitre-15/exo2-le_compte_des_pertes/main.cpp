#include <algorithm>
#include <cstdio>
#include <vector>

int main() {
    long long I, B;
    int N;
    if (std::scanf("%lld %lld", &I, &B) != 2) return 0;
    if (std::scanf("%d", &N) != 1) N = 0;
    std::vector<long long> v;
    for (int i = 0; i < N; i++) {
        long long x;
        if (std::scanf("%lld", &x) != 1) break;
        v.push_back(x);
    }
    N = static_cast<int>(v.size());
    if (N == 0) {
        std::printf("RECUS 0\nDOUBLONS 0\nATTENDUS 0\nPERDUS 0\nTAUX 0.00\nRAFALE 0\nSILENCE 0\nVERDICT FLUIDE\n");
        return 0;
    }
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
    long long r = static_cast<long long>(v.size());
    long long d = N - r;
    long long a = v.back() - v.front() + 1;
    long long p = a - r;
    long long t100 = (2 * p * 10000 + a) / (2 * a);
    long long m = 0;
    for (size_t i = 1; i < v.size(); i++) m = std::max(m, v[i] - v[i - 1] - 1);
    long long s = (m + 1) * I;
    std::printf("RECUS %lld\n", r);
    std::printf("DOUBLONS %lld\n", d);
    std::printf("ATTENDUS %lld\n", a);
    std::printf("PERDUS %lld\n", p);
    std::printf("TAUX %lld.%02lld\n", t100 / 100, t100 % 100);
    std::printf("RAFALE %lld\n", m);
    std::printf("SILENCE %lld\n", s);
    std::printf("VERDICT %s\n", s > B ? "FIGE" : "FLUIDE");
    return 0;
}
//Resultat execution
//RECUS 9, DOUBLONS 1, ATTENDUS 13, PERDUS 4, TAUX 30.77, RAFALE 2, SILENCE 150, VERDICT FIGE
