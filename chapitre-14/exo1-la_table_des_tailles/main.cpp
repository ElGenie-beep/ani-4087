#include <cmath>
#include <cstdio>

int main() {
    const double PI = 3.14159265358979323846;
    long long L, C;
    int N;
    if (std::scanf("%lld %lld", &L, &C) != 2) return 0;
    if (std::scanf("%d", &N) != 1) N = 0;
    double D = static_cast<double>(L) / static_cast<double>(C);
    double A = 20.0 / D;
    int lisibles = 0;
    for (int i = 0; i < N; i++) {
        long long h, d;
        if (std::scanf("%lld %lld", &h, &d) != 2) break;
        double a = 2.0 * std::atan(static_cast<double>(h) / (2.0 * static_cast<double>(d))) * 180.0 / PI;
        double p = a * D;
        const char *verdict = "LISIBLE";
        if (p < 12.0) verdict = "ILLISIBLE";
        else if (p < 20.0) verdict = "PENIBLE";
        else lisibles++;
        double m = 2.0 * static_cast<double>(d) * std::tan(A * PI / 180.0 / 2.0);
        long long mm = static_cast<long long>(std::ceil(m));
        std::printf("%lld %lld %.1f %s %lld\n", h, d, p, verdict, mm);
    }
    std::printf("LISIBLES %d SUR %d\n", lisibles, N);
    return 0;
}

//Resultat execution
//30 1500 24.6 LISIBLE 25
//20 1500 16.4 PENIBLE 25
//5 500 12.3 PENIBLE 9
//175 10000 21.5 LISIBLE 163
//LISIBLES 2 SUR 4
