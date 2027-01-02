#include <iostream>
#include <vector>

static std::vector<long long> lireNotes(int n) {
    std::vector<long long> v(n);
    for (int i = 0; i < n; i++) std::cin >> v[i];
    return v;
}

// Moyenne en dixiemes : (20 * somme + n) / (2 * n), division entiere.
static long long moyenneDixiemes(const std::vector<long long> &v) {
    long long somme = 0;
    for (long long x : v) somme += x;
    long long n = static_cast<long long>(v.size());
    return (20 * somme + n) / (2 * n);
}

static void ecrireDixiemes(long long d) {
    std::cout << d / 10 << "." << d % 10;
}

static void seance(const char *nom, const std::vector<long long> &lieu, const std::vector<long long> &notice) {
    long long gagne = 0, perd = 0;
    for (long long a : lieu) {
        for (long long b : notice) {
            if (a > b) gagne++;
            else if (a < b) perd++;
        }
    }
    const char *verdict = "INDISTINCT";
    if (gagne > perd && gagne >= 3 * perd) verdict = "LIEU";
    else if (perd > gagne && perd >= 3 * gagne) verdict = "NOTICE";
    std::cout << nom << " LIEU ";
    ecrireDixiemes(moyenneDixiemes(lieu));
    std::cout << " NOTICE ";
    ecrireDixiemes(moyenneDixiemes(notice));
    std::cout << " GAGNE " << gagne << " PERD " << perd << " VERDICT " << verdict << "\n";
}

int main() {
    int nA = 0, nB = 0;
    if (!(std::cin >> nA >> nB)) return 0;
    std::vector<long long> lieuImm = lireNotes(nA);
    std::vector<long long> lieuDif = lireNotes(nA);
    std::vector<long long> notImm = lireNotes(nB);
    std::vector<long long> notDif = lireNotes(nB);
    seance("IMMEDIAT", lieuImm, notImm);
    seance("DIFFERE", lieuDif, notDif);
    long long grand = nA > nB ? nA : nB;
    long long petit = nA > nB ? nB : nA;
    std::cout << "TAILLES " << nA << " " << nB << " "
              << (2 * grand > 3 * petit ? "DESEQUILIBRE" : "EQUILIBRE") << "\n";
    return 0;
}
