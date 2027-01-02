#include <iostream>
#include <string>

int main() {
    long long R = 0, S = 0;
    int K = 0;
    if (!(std::cin >> R >> S >> K)) K = 0;
    std::string meilleur = "AUCUN";
    long long meilleurO = 0, meilleurE = 0;
    for (int i = 0; i < K; i++) {
        std::string nom;
        int bp = 0, bq = 0;
        std::cin >> nom >> bp >> bq;
        long long b = 3LL * bp + (bq == 32 ? 128 : 2 + 3LL * bq);
        long long o = (b + 7) / 8;
        long long centiemes = (5600 + o) / (2 * o);
        long long e = 0;
        if (bp != 32) {
            long long n = (1LL << bp) - 1;
            e = (1000 * R + n - 1) / n;
        }
        const char *verdict = "OK";
        if (3 * o > 28) verdict = "TROP_GROS";
        else if (e > S) verdict = "PERCEPTIBLE";
        std::cout << nom << " BITS " << b << " OCTETS " << o << " FACTEUR " << centiemes / 100 << "."
                  << (centiemes % 100 < 10 ? "0" : "") << centiemes % 100 << " ERREUR " << e << " " << verdict << "\n";
        if (std::string(verdict) == "OK") {
            if (meilleur == "AUCUN" || o < meilleurO || (o == meilleurO && e < meilleurE)) {
                meilleur = nom; meilleurO = o; meilleurE = e;
            }
        }
    }
    std::cout << "MEILLEUR " << meilleur << "\n";
    return 0;
}
//Resultat execution
//BRUT BITS 224 OCTETS 28 FACTEUR 1.00 ERREUR 0 TROP_GROS
//DEMI BITS 98 OCTETS 13 FACTEUR 2.15 ERREUR 31 TROP_GROS
//SERRE BITS 71 OCTETS 9 FACTEUR 3.11 ERREUR 123 PERCEPTIBLE
//FIN BITS 71 OCTETS 9 FACTEUR 3.11 ERREUR 62 OK
//MEILLEUR FIN
