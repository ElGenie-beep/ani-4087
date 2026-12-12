#include <cmath>
#include <cstdio>

int main() {
    double cx, cy, zp, W, H;
    long long PX, PY;
    int R;
    if (std::scanf("%lf %lf %lf %lf %lf", &cx, &cy, &zp, &W, &H) != 5) return 0;
    if (std::scanf("%lld %lld", &PX, &PY) != 2) return 0;
    if (std::scanf("%d", &R) != 1) R = 0;
    int touches = 0;
    for (int i = 1; i <= R; i++) {
        double ox, oy, oz, dx, dy, dz;
        if (std::scanf("%lf %lf %lf %lf %lf %lf", &ox, &oy, &oz, &dx, &dy, &dz) != 6) break;
        if (oz <= zp) { std::printf("%d DOS\n", i); continue; }
        if (dz == 0.0) { std::printf("%d PARALLELE\n", i); continue; }
        if (dz > 0.0) { std::printf("%d OPPOSE\n", i); continue; }
        double t = (zp - oz) / dz;
        double x = ox + t * dx;
        double y = oy + t * dy;
        double u = (x - (cx - W / 2.0)) / W;
        double v = ((cy + H / 2.0) - y) / H;
        if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0) { std::printf("%d HORS\n", i); continue; }
        long long col = static_cast<long long>(std::floor(u * static_cast<double>(PX)));
        long long lig = static_cast<long long>(std::floor(v * static_cast<double>(PY)));
        touches++;
        std::printf("%d PIXEL %lld %lld\n", i, col, lig);
    }
    std::printf("TOUCHES %d SUR %d\n", touches, R);
    return 0;
}

//Resultat execution
//1 PIXEL 563 332
//2 PARALLELE
//3 DOS
//4 HORS
//5 OPPOSE
//TOUCHES 1 SUR 5
