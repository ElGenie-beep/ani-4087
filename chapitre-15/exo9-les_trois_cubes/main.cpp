#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

int main() {
    long long M;
    char mode[32];
    if (std::scanf("%lld %31s", &M, mode) != 2) return 0;
    bool filtre = (std::string(mode) == "FILTRE");
    long long ex, ey, ez;
    if (std::scanf("%lld %lld %lld", &ex, &ey, &ez) != 3) return 0;
    int C;
    if (std::scanf("%d", &C) != 1) return 0;
    std::vector<std::string> couleurs;
    for (int i = 0; i < C; i++) {
        char nom[64];
        if (std::scanf("%63s", nom) != 1) break;
        couleurs.push_back(nom);
    }
    C = static_cast<int>(couleurs.size());
    int N;
    if (std::scanf("%d", &N) != 1) N = 0;
    static const long long av[4][2] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
    static const long long dr[4][2] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
    std::vector<long long> ids;
    int dessines = 0;
    bool uni = false;
    for (int i = 0; i < N; i++) {
        long long id, hx, hy, hz, k;
        if (std::scanf("%lld %lld %lld %lld %lld", &id, &hx, &hy, &hz, &k) != 5) break;
        if (filtre && id == M) {
            std::printf("%lld SOI IGNORE\n", id);
            continue;
        }
        size_t rang = ids.size();
        for (size_t j = 0; j < ids.size(); j++)
            if (ids[j] == id) { rang = j; break; }
        if (rang == ids.size()) ids.push_back(id);
        k = ((k % 4) + 4) % 4;
        long long rx = hx + 100 * av[k][0];
        long long rz = hz + 100 * av[k][1];
        std::printf("%lld COULEUR %s REGARD %lld %lld %lld\n", id, couleurs[rang % C].c_str(), rx, hy, rz);
        dessines++;
        long long vx = ex - hx, vy = ey - hy, vz = ez - hz;
        long long G = vx * dr[k][0] + vz * dr[k][1];
        long long F = vx * av[k][0] + vz * av[k][1];
        if (std::llabs(G) < 90 && std::llabs(vy) < 110 && std::llabs(F) < 100) uni = true;
    }
    std::printf("DESSINES %d CUBES %d\n", dessines, 3 * dessines);
    std::printf("ECRAN %s\n", uni ? "UNI" : "NORMAL");
    return 0;
}
//Resultat execution
//7 SOI IGNORE
//3 COULEUR ROUGE REGARD 1000 1650 -1900
//5 COULEUR VERT REGARD -900 1800 -1500
//3 COULEUR ROUGE REGARD 1000 1650 -1850
//DESSINES 3 CUBES 9
//ECRAN NORMAL
