#include <cmath>
#include <cstdio>
#include <vector>

int main() {
    int N;
    if (std::scanf("%d", &N) != 1) return 0;
    std::vector<double> t(N), x(N), l(N);
    for (int i = 0; i < N; i++) {
        if (std::scanf("%lf %lf %lf", &t[i], &x[i], &l[i]) != 3) return 0;
    }
    int M;
    if (std::scanf("%d", &M) != 1) M = 0;
    std::vector<double> u(M);
    for (int i = 0; i < M; i++) {
        if (std::scanf("%lf", &u[i]) != 1) { M = i; break; }
    }
    double sautBrut = 0.0, sautLisse = 0.0;
    double precBrut = 0.0, precLisse = 0.0;
    for (int k = 0; k < M; k++) {
        double uk = u[k];
        // BRUT : dernier t <= u, sinon la premiere pose
        int ib = 0;
        for (int i = 0; i < N; i++)
            if (t[i] <= uk) ib = i;
        double xb = x[ib], lb = l[ib];
        // LISSE
        double xl, ll;
        if (uk <= t[0]) {
            xl = x[0]; ll = l[0];
        } else if (uk >= t[N - 1]) {
            xl = x[N - 1]; ll = l[N - 1];
        } else {
            int a = 0;
            for (int i = 0; i + 1 < N; i++)
                if (t[i] <= uk && uk < t[i + 1]) { a = i; break; }
            int b = a + 1;
            double f = (uk - t[a]) / (t[b] - t[a]);
            xl = x[a] + f * (x[b] - x[a]);
            long long la = std::llround(l[a]), lb2 = std::llround(l[b]);
            long long diff = (lb2 - la + 540) % 360;
            if (diff < 0) diff += 360;
            double e = static_cast<double>(diff - 180);
            ll = l[a] + f * e;
            ll = std::fmod(ll, 360.0);
            if (ll < 0.0) ll += 360.0;
        }
        std::printf("%.0f BRUT %.0f %.0f LISSE %.1f %.1f\n", uk, xb, lb, xl, ll);
        if (k > 0) {
            double sb = std::fabs(xb - precBrut), sl = std::fabs(xl - precLisse);
            if (sb > sautBrut) sautBrut = sb;
            if (sl > sautLisse) sautLisse = sl;
        }
        precBrut = xb;
        precLisse = xl;
    }
    std::printf("SAUT_MAX BRUT %.1f LISSE %.1f\n", sautBrut, sautLisse);
    return 0;
}

//Resultat exection
