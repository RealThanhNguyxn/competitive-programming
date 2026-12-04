#include <bits/stdc++.h>
using namespace std;
using ld = long double;

struct State {
    int center;  // -1 if none
    vector<pair<int, int>> pairs;  // each sorted, list sorted
};

string stateKey(const State& st) {
    string key;
    key += to_string(st.center);
    key += '|';
    for (auto& pr : st.pairs) {
        key += to_string(pr.first);
        key += ',';
        key += to_string(pr.second);
        key += ';';
    }
    return key;
}

bool isAbsorbing(const State& st) {
    for (auto& pr : st.pairs) if (pr.first != pr.second) return false;
    return true;
}

State canonicalize(State st) {
    vector<int> letters;
    if (st.center >= 0) letters.push_back(st.center);
    for (auto& pr : st.pairs) {
        letters.push_back(pr.first);
        letters.push_back(pr.second);
    }
    sort(letters.begin(), letters.end());
    letters.erase(unique(letters.begin(), letters.end()), letters.end());
    int d = letters.size();
    vector<int> ids(d);
    iota(ids.begin(), ids.end(), 0);
    State best;
    string bestKey;
    bool first = true;
    do {
        unordered_map<int, int> mp;
        for (int i = 0; i < d; i++) mp[letters[i]] = ids[i];
        State cur;
        cur.center = st.center >= 0 ? mp[st.center] : -1;
        for (auto& pr : st.pairs) {
            int a = mp[pr.first], b = mp[pr.second];
            if (a > b) swap(a, b);
            cur.pairs.push_back({a, b});
        }
        sort(cur.pairs.begin(), cur.pairs.end());
        string key = stateKey(cur);
        if (first || key < bestKey) {
            best = cur;
            bestKey = key;
            first = false;
        }
    } while (next_permutation(ids.begin(), ids.end()));
    return best;
}

vector<pair<State, int>> transitions(const State& st) {
    int k = st.pairs.size();
    int n = 2 * k + (st.center >= 0 ? 1 : 0);
    vector<int> letters;
    for (auto& pr : st.pairs) {
        letters.push_back(pr.first);
        letters.push_back(pr.second);
    }
    if (st.center >= 0) letters.push_back(st.center);
    map<string, pair<State, int>> mp;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            vector<int> nl = letters;
            swap(nl[i], nl[j]);
            State ns;
            ns.center = st.center >= 0 ? nl.back() : -1;
            for (int s = 0; s < k; s++) {
                int a = nl[2 * s], b = nl[2 * s + 1];
                if (a > b) swap(a, b);
                ns.pairs.push_back({a, b});
            }
            sort(ns.pairs.begin(), ns.pairs.end());
            string key = stateKey(ns);
            auto it = mp.find(key);
            if (it == mp.end()) mp[key] = {ns, 1};
            else it->second.second++;
        }
    }
    vector<pair<State, int>> out;
    for (auto& kv : mp) out.push_back(kv.second);
    return out;
}

ld expectedSwaps(State init) {
    if (isAbsorbing(init)) return 0.0L;
    int k = init.pairs.size();
    int n = 2 * k + (init.center >= 0 ? 1 : 0);
    if (n < 2) return 0.0L;
    int totalPairs = n * (n - 1) / 2;

    vector<State> states;
    unordered_map<string, int> index;
    queue<int> qq;
    states.push_back(init);
    index[stateKey(init)] = 0;
    qq.push(0);
    vector<vector<pair<State, int>>> allTrans;
    while (!qq.empty()) {
        int id = qq.front();
        qq.pop();
        if ((int)allTrans.size() <= id) allTrans.resize(id + 1);
        auto tr = transitions(states[id]);
        allTrans[id] = tr;
        for (auto& pr : tr) {
            if (isAbsorbing(pr.first)) continue;
            string key = stateKey(pr.first);
            if (!index.count(key)) {
                int nid = states.size();
                index[key] = nid;
                states.push_back(pr.first);
                qq.push(nid);
            }
        }
    }
    int S = states.size();
    vector<vector<ld>> A(S, vector<ld>(S + 1, 0.0L));
    for (int i = 0; i < S; i++) {
        A[i][i] = 1.0L;
        A[i][S] = 1.0L;
        for (auto& pr : allTrans[i]) {
            if (isAbsorbing(pr.first)) continue;
            int j = index[stateKey(pr.first)];
            A[i][j] -= (ld)pr.second / (ld)totalPairs;
        }
    }
    for (int col = 0, row = 0; col < S && row < S; col++, row++) {
        int piv = row;
        for (int i = row; i < S; i++) if (fabsl(A[i][col]) > fabsl(A[piv][col])) piv = i;
        swap(A[piv], A[row]);
        ld div = A[row][col];
        for (int j = col; j <= S; j++) A[row][j] /= div;
        for (int i = 0; i < S; i++) {
            if (i == row) continue;
            ld factor = A[i][col];
            if (factor == 0.0L) continue;
            for (int j = col; j <= S; j++) A[i][j] -= factor * A[row][j];
        }
    }
    return A[0][S];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    const char* outPath = getenv("OUTPUT_PATH");
    ofstream fout;
    if (outPath) fout.open(outPath);
    ostream& out = outPath ? fout : cout;
    unordered_map<string, ld> cache;
    while (T--) {
        string s;
        cin >> s;
        int n = s.size();
        State st;
        st.center = (n % 2) ? (s[n / 2] - 'a') : -1;
        for (int i = 0; i < n / 2; i++) {
            int a = s[i] - 'a';
            int b = s[n - 1 - i] - 'a';
            if (a > b) swap(a, b);
            st.pairs.push_back({a, b});
        }
        sort(st.pairs.begin(), st.pairs.end());
        State canon = canonicalize(st);
        string key = stateKey(canon);
        ld ans;
        auto it = cache.find(key);
        if (it != cache.end()) ans = it->second;
        else {
            ans = expectedSwaps(canon);
            cache[key] = ans;
        }
        long long scaled = (long long)floor(ans * 10000.0L + 0.5L + 1e-9L);
        out << scaled / 10000 << "." << setw(4) << setfill('0') << scaled % 10000 << "\n";
        out << setfill(' ');
    }
    return 0;
}
