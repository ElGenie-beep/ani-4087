#include <iostream>
#include <set>
#include <string>
#include <vector>

struct Piles { std::vector<long long> annuler, refaire; };

static void afficher(const char *titre, const std::set<long long> &s) {
    std::cout << titre;
    if (s.empty()) std::cout << " AUCUN";
    for (long long id : s) std::cout << " " << id;
    std::cout << "\n";
}

int main() {
    int N = 0;
    if (!(std::cin >> N)) N = 0;
    Piles auteur[10], commun;
    long long compte[10] = {0};
    std::set<long long> presA, presC;
    int surprises = 0;
    for (int i = 1; i <= N; i++) {
        int a = 0;
        std::string action;
        std::cin >> a >> action;
        std::string x = "REFUSE", y = "REFUSE";
        if (action == "POSER") {
            long long id = a * 1000000LL + (++compte[a]);
            auteur[a].annuler.push_back(id); auteur[a].refaire.clear();
            commun.annuler.push_back(id);    commun.refaire.clear();
            presA.insert(id); presC.insert(id);
            x = y = std::to_string(id);
        } else if (action == "ANNULER") {
            Piles &pa = auteur[a];
            if (!pa.annuler.empty()) {
                long long id = pa.annuler.back(); pa.annuler.pop_back();
                pa.refaire.push_back(id); presA.erase(id); x = std::to_string(id);
            }
            if (!commun.annuler.empty()) {
                long long id = commun.annuler.back(); commun.annuler.pop_back();
                commun.refaire.push_back(id); presC.erase(id); y = std::to_string(id);
                if (id / 1000000 != a) surprises++;
            }
        } else {
            Piles &pa = auteur[a];
            if (!pa.refaire.empty()) {
                long long id = pa.refaire.back(); pa.refaire.pop_back();
                pa.annuler.push_back(id); presA.insert(id); x = std::to_string(id);
            }
            if (!commun.refaire.empty()) {
                long long id = commun.refaire.back(); commun.refaire.pop_back();
                commun.annuler.push_back(id); presC.insert(id); y = std::to_string(id);
                if (id / 1000000 != a) surprises++;
            }
        }
        std::cout << i << " " << a << " " << action << " AUTEUR " << x << " COMMUN " << y << "\n";
    }
    afficher("PRESENTS AUTEUR", presA);
    afficher("PRESENTS COMMUN", presC);
    std::cout << "SURPRISES " << surprises << "\n";
    return 0;
}

//Resultat execution
//1 1 POSER AUTEUR 1000001 COMMUN 1000001
//2 2 POSER AUTEUR 2000001 COMMUN 2000001
//3 1 ANNULER AUTEUR 1000001 COMMUN 2000001
//4 2 POSER AUTEUR 2000002 COMMUN 2000002
//5 1 REFAIRE AUTEUR 1000001 COMMUN REFUSE
//6 2 ANNULER AUTEUR 2000002 COMMUN 2000002
//PRESENTS AUTEUR 1000001 2000001
//PRESENTS COMMUN 1000001
//SURPRISES 1
