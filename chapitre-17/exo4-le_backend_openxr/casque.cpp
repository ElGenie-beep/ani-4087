#include <iostream>
#include <string>

class Backend {
public:
    virtual ~Backend() {}
    virtual std::string Nom() const = 0;
    virtual int Niveau() const = 0;
    virtual int Cadence() const = 0;
};

class Casque : public Backend {
public:
    explicit Casque(int hz) : hz_(hz) {}
    std::string Nom() const override { return "CASQUE"; }
    int Niveau() const override { return 1; }
    int Cadence() const override { return hz_; }
private:
    int hz_;
};

class Simulateur : public Backend {
public:
    std::string Nom() const override { return "SIMULATEUR"; }
    int Niveau() const override { return 2; }
    int Cadence() const override { return 72; }
};

class Logiciel : public Backend {
public:
    std::string Nom() const override { return "LOGICIEL"; }
    int Niveau() const override { return 3; }
    int Cadence() const override { return 72; }
};

// L'application ne connait que l'interface Backend.
static void Application(const Backend &b, const std::string &nom) {
    std::cout << nom << " NIVEAU " << b.Niveau() << " BACKEND " << b.Nom() << " CADENCE " << b.Cadence() << "\n";
}

int main() {
    int N = 0;
    if (!(std::cin >> N)) N = 0;
    int parNiveau[4] = {0, 0, 0, 0};
    for (int i = 0; i < N; i++) {
        std::string nom, ordre;
        int env, loader, direct, liaison, carte, hz;
        std::cin >> nom >> env >> loader >> direct >> liaison >> carte >> ordre >> hz;
        const char *source = nullptr;
        if (env) source = "ENV";
        else if (loader) source = "LOADER";
        else if (direct) source = "DIRECT";
        bool lie = false;
        if (source) {
            std::cout << nom << " RUNTIME " << source << "\n";
            bool ordreBon = (ordre == "S");
            if (liaison == 1 && ordreBon) { lie = true; std::cout << nom << " LIAISON REUSSIE\n"; }
            else if (liaison == 1) std::cout << nom << " LIAISON ECHEC_ORDRE\n";
            else std::cout << nom << " LIAISON ECHEC\n";
        } else {
            std::cout << nom << " RUNTIME AUCUN\n";
        }
        if (lie) { Casque c(hz); Application(c, nom); parNiveau[1]++; }
        else if (carte == 1) { Simulateur s; Application(s, nom); parNiveau[2]++; }
        else { Logiciel l; Application(l, nom); parNiveau[3]++; }
    }
    std::cout << "CASQUE " << parNiveau[1] << " SIMULATEUR " << parNiveau[2] << " LOGICIEL " << parNiveau[3] << "\n";
    return 0;
}
