#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main() {
    double ax = 0, az = 0;
    int S = 0;
    std::cin >> ax >> az >> S;
    std::vector<std::string> noms(S);
    std::vector<double> sx(S), sz(S);
    for (int i = 0; i < S; i++) std::cin >> noms[i] >> sx[i] >> sz[i];
    int L = 0;
    if (!(std::cin >> L)) L = 0;
    std::vector<int> trouve(S, 0);
    std::vector<bool> ok(S, false);
    const double pi = std::acos(-1.0);
    for (int k = 0; k < L; k++) {
        int lacet = 0;
        std::cin >> lacet;
        double r = lacet * pi / 180.0;
        double dr_x = std::cos(r), dr_z = -std::sin(r);
        double av_x = -std::sin(r), av_z = -std::cos(r);
        for (int i = 0; i < S; i++) {
            double vx = (sx[i] - ax) / 1000.0, vz = (sz[i] - az) / 1000.0;
            double d = std::sqrt(vx * vx + vz * vz);
            double c = (vx * dr_x + vz * dr_z) / d;
            c = std::max(-1.0, std::min(1.0, c));
            double att = 1.0 / std::max(d, 1.0);
            double G = att * (1 - c) / 2, D = att * (1 + c) / 2;
            const char *verdict;
            if (D > 1.3 * G) verdict = "A_DROITE";
            else if (G > 1.3 * D) verdict = "A_GAUCHE";
            else if (vx * av_x + vz * av_z > 0) verdict = "AMBIGU_DEVANT";
            else verdict = "AMBIGU_DERRIERE";
            if (!ok[i] && std::string(verdict) == "AMBIGU_DEVANT") { ok[i] = true; trouve[i] = lacet; }
            std::printf("%d %s %.3f %.3f %s\n", lacet, noms[i].c_str(), G, D, verdict);
        }
    }
    for (int i = 0; i < S; i++) {
        if (ok[i]) std::printf("%s TROUVE %d\n", noms[i].c_str(), trouve[i]);
        else std::printf("%s PAS_TROUVE\n", noms[i].c_str());
    }
    return 0;
}
//Resultat execution
//0 RADIO 0.000 0.667 A_DROITE
//0 HORLOGE 0.250 0.250 AMBIGU_DEVANT
//90 RADIO 0.333 0.333 AMBIGU_DERRIERE
//90 HORLOGE 0.000 0.500 A_DROITE
//180 RADIO 0.667 0.000 A_GAUCHE
//180 HORLOGE 0.250 0.250 AMBIGU_DERRIERE
//270 RADIO 0.333 0.333 AMBIGU_DEVANT
//270 HORLOGE 0.500 0.000 A_GAUCHE
//RADIO TROUVE 270
//HORLOGE TROUVE 0
