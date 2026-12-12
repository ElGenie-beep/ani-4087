#include <cmath>
#include <cstdio>
#include <set>
#include <utility>
#include <vector>
#include <string>

int main() {
    const double PI = 3.14159265358979323846;
    long long hx, hy, hz, sx, sy, sz;
    if (std::scanf("%lld %lld %lld", &hx, &hy, &hz) != 3) return 0;
    if (std::scanf("%lld %lld %lld", &sx, &sy, &sz) != 3) return 0;
    char mot[32];
    if (std::scanf("%31s", mot) != 1) return 0;
    std::string mode = mot;
    int N;
    if (std::scanf("%d", &N) != 1) N = 0;
    std::vector<long long> lacets;
    for (int i = 0; i < N; i++) {
        long long l;
        if (std::scanf("%lld", &l) != 1) break;
        lacets.push_back(l);
    }
    double vx = (sx - hx) / 100.0, vy = (sy - hy) / 100.0, vz = (sz - hz) / 100.0;
    double dist = std::sqrt(vx * vx + vy * vy + vz * vz);
    bool meme = (sx == hx && sy == hy && sz == hz);
    std::set<std::pair<long long, long long>> couples;
    for (size_t i = 0; i < lacets.size(); i++) {
        long long lu = lacets[i];
        long long L = (mode == "FIGEE") ? lacets[0] : lu;
        double g, d;
        if (meme) {
            g = 1.0; d = 1.0;
        } else {
            double r = L * PI / 180.0;
            double c = (vx * std::cos(r) - vz * std::sin(r)) / dist;
            double att = (dist > 1.0) ? 1.0 / dist : 1.0;
            g = att * (1.0 - c) / 2.0;
            d = att * (1.0 + c) / 2.0;
        }
        const char *cote = "INCERTAIN";
        if (d > 1.3 * g) cote = "DROITE";
        else if (g > 1.3 * d) cote = "GAUCHE";
        long long gi = std::llround(g * 1000.0), di = std::llround(d * 1000.0);
        if (gi < 0) gi = 0;
        if (di < 0) di = 0;
        couples.insert(std::make_pair(gi, di));
        std::printf("%lld %lld.%03lld %lld.%03lld %s\n", lu, gi / 1000, gi % 1000, di / 1000, di % 1000, cote);
    }
    std::printf("DIFFERENTES %d\n", static_cast<int>(couples.size()));
    return 0;
}

//Resultat execution
//0 0.016 0.616 DROITE
//45 0.104 0.528 DROITE
//90 0.316 0.316 INCERTAIN
//135 0.528 0.104 GAUCHE
//180 0.616 0.016 GAUCHE
//270 0.316 0.316 INCERTAIN
//DIFFERENTES 5
