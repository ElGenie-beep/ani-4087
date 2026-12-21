#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

struct Message {
    long long arrivee;
    long long id;
    std::string action;
    int ordre;
};

int main() {
    int N;
    if (std::scanf("%d", &N) != 1) return 0;
    std::vector<Message> msgs;
    for (int i = 0; i < N; i++) {
        long long t, id, lat;
        char action[32];
        if (std::scanf("%lld %lld %31s %lld", &t, &id, action, &lat) != 4) break;
        Message m;
        m.arrivee = t + lat;
        m.id = id;
        m.action = action;
        m.ordre = i;
        msgs.push_back(m);
    }
    std::stable_sort(msgs.begin(), msgs.end(), [](const Message &a, const Message &b) { return a.arrivee < b.arrivee; });
    long long proprietaire = 0;
    int accordes = 0, refuses = 0, ignores = 0;
    for (size_t i = 0; i < msgs.size(); i++) {
        const Message &m = msgs[i];
        const char *resultat;
        if (m.action == "PRENDRE") {
            if (proprietaire == 0) {
                proprietaire = m.id;
                resultat = "ACCORDE";
                accordes++;
            } else {
                resultat = "REFUSE";
                refuses++;
            }
        } else {
            if (proprietaire != 0 && proprietaire == m.id) {
                proprietaire = 0;
                resultat = "RENDU";
            } else {
                resultat = "IGNORE";
                ignores++;
            }
        }
        std::printf("%lld %lld %s %s\n", m.arrivee, m.id, m.action.c_str(), resultat);
    }
    std::printf("ACCORDES %d REFUSES %d IGNORES %d\n", accordes, refuses, ignores);
    std::printf("PROPRIETAIRE %lld\n", proprietaire);
    return 0;
}
