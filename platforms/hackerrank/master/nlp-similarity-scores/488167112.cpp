#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<string> docs = {
        "I'd like an apple.",
        "An apple a day keeps the doctor away.",
        "Never compare an apple to an orange.",
        "I prefer scikit-learn to orange."
    };
    int N = docs.size();
    vector<map<string, int>> tf(N);
    map<string, int> df;
    for (int i = 0; i < N; i++) {
        string cur;
        auto flush = [&]() {
            if (cur.size() >= 2) tf[i][cur]++;
            cur.clear();
        };
        for (char ch : docs[i]) {
            if (isalpha((unsigned char)ch) || isdigit((unsigned char)ch))
                cur += (char)tolower((unsigned char)ch);
            else
                flush();
        }
        flush();
        for (auto &kv : tf[i]) df[kv.first]++;
    }
    vector<map<string, double>> v(N);
    vector<double> norm(N, 0);
    for (int i = 0; i < N; i++) {
        for (auto &kv : tf[i]) {
            double idf = log((1.0 + N) / (1.0 + df[kv.first])) + 1.0;
            v[i][kv.first] = kv.second * idf;
            norm[i] += v[i][kv.first] * v[i][kv.first];
        }
        norm[i] = sqrt(norm[i]);
    }
    int best = 2;
    double bestSim = -1;
    for (int i = 1; i < N; i++) {
        double dot = 0;
        for (auto &kv : v[0]) {
            auto it = v[i].find(kv.first);
            if (it != v[i].end()) dot += kv.second * it->second;
        }
        double sim = dot / (norm[0] * norm[i]);
        if (sim > bestSim) { bestSim = sim; best = i + 1; }
    }
    cout << best;
    return 0;
}
