// Chapitre 05 - Exercice 5 : Quatre filtres, une mesure (mesure en microsecondes, a lancer en Release)
#include "NKImage/Core/NkImage.h"
#include "NKTime/NkChrono.h"
#include <cstdio>
#include <cstring>

using namespace nkentseu;

static bool PixelDiffere(const NkImage& a, const NkImage& b, int x, int y) {
    auto pa = a.GetPixel(x, y);
    auto pb = b.GetPixel(x, y);
    return std::memcmp(&pa, &pb, sizeof(pa)) != 0;
}

int main() {
    NkImage photo;
    if (!photo.Load("photo.jpg")) { std::printf("photo.jpg introuvable\n"); return 1; }
    photo.Resize(2048, 2048, NkResizeFilter::NK_BILINEAR);
    photo.SavePNG("source2048.png");

    struct Filtre { const char* nom; NkResizeFilter id; const char* sortie; };
    const Filtre filtres[4] = {
        {"NK_NEAREST",  NkResizeFilter::NK_NEAREST,  "nearest.png"},
        {"NK_BILINEAR", NkResizeFilter::NK_BILINEAR, "bilinear.png"},
        {"NK_BICUBIC",  NkResizeFilter::NK_BICUBIC,  "bicubic.png"},
        {"NK_LANCZOS3", NkResizeFilter::NK_LANCZOS3, "lanczos3.png"},
    };

    const int repetitions = 20;
    double moyenne[4];
    NkImage resultat[4];

    for (int f = 0; f < 4; ++f) {
        double total = 0.0;
        for (int r = 0; r < repetitions; ++r) {
            NkImage source;
            source.Load("source2048.png");
            NkChrono chrono;
            source.Resize(256, 256, filtres[f].id);
            total += static_cast<double>(chrono.Elapsed().ToMicroseconds());
            if (r == repetitions - 1) resultat[f] = source;
        }
        moyenne[f] = total / repetitions;
        resultat[f].SavePNG(filtres[f].sortie);
    }

    std::FILE* out = std::fopen("mesures.txt", "wb");
    if (!out) return 1;
    for (int f = 0; f < 4; ++f) {
        long differences = 0;
        for (int y = 0; y < 256; ++y)
            for (int x = 0; x < 256; ++x)
                if (PixelDiffere(resultat[f], resultat[1], x, y)) ++differences;
        std::fprintf(out, "%s : %.0f us, differences : %ld\n", filtres[f].nom, moyenne[f], differences);
    }
    std::fclose(out);
    return 0;
}
