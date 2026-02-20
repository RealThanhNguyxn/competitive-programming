#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;
using Mat = vector<vector<long long>>;

// ── NFA ──────────────────────────────────────────────────────────────────────
int NS;
vector<vector<pair<int,int>>> adj; // (to, c), c=-1 → epsilon

int newState() { adj.push_back({}); return NS++; }
void addEps(int u, int v)       { adj[u].push_back({v, -1}); }
void addCh (int u, int v, int c){ adj[u].push_back({v,  c}); }

struct NFA { int s, a; };

NFA parse(const string& r, int& p) {
    if (r[p] == 'a' || r[p] == 'b') {
        int c = (r[p++] == 'b') ? 1 : 0;
        int u = newState(), v = newState();
        addCh(u, v, c);
        return {u, v};
    }
    p++; // '('
    NFA L = parse(r, p);

    if (r[p] == '*') {           // (L*)
        p += 2;                  // skip '*)'
        int u = newState(), v = newState();
        addEps(u, L.s); addEps(u, v);
        addEps(L.a, L.s); addEps(L.a, v);
        return {u, v};
    } else if (r[p] == '|') {   // (L|R)
        p++;
        NFA R = parse(r, p);
        p++;                     // ')'
        int u = newState(), v = newState();
        addEps(u, L.s); addEps(u, R.s);
        addEps(L.a, v); addEps(R.a, v);
        return {u, v};
    } else {                     // (LR)
        NFA R = parse(r, p);
        p++;                     // ')'
        addEps(L.a, R.s);
        return {L.s, R.a};
    }
}

// ── Epsilon closure ───────────────────────────────────────────────────────────
set<int> epsClosure(const set<int>& init) {
    set<int> res = init;
    queue<int> q;
    for (int s : init) q.push(s);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (auto [v, c] : adj[u])
            if (c == -1 && !res.count(v)) { res.insert(v); q.push(v); }
    }
    return res;
}

set<int> move_(const set<int>& cur, int c) {
    set<int> res;
    for (int u : cur)
        for (auto [v, ch] : adj[u])
            if (ch == c) res.insert(v);
    return res;
}

// ── Matrix operations ─────────────────────────────────────────────────────────
Mat matmul(const Mat& A, const Mat& B) {
    int n = A.size();
    Mat C(n, vector<long long>(n, 0));
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++) if (A[i][k])
            for (int j = 0; j < n; j++)
                C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
    return C;
}

Mat matpow(Mat M, long long p) {
    int n = M.size();
    Mat R(n, vector<long long>(n, 0));
    for (int i = 0; i < n; i++) R[i][i] = 1; // identity
    for (; p; p >>= 1) {
        if (p & 1) R = matmul(R, M);
        M = matmul(M, M);
    }
    return R;
}

// ── Main ──────────────────────────────────────────────────────────────────────
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T; cin >> T;
    while (T--) {
        string reg; long long n;
        cin >> reg >> n;

        // Reset NFA
        NS = 0; adj.clear();
        int p = 0;
        NFA nfa = parse(reg, p);

        // ── Subset construction (NFA → DFA) ──────────────────────────────────
        map<set<int>, int> sid;
        vector<set<int>>   sets;
        vector<bool>       accept;
        vector<array<int,2>> tr;

        auto getId = [&](const set<int>& s) -> int {
            auto it = sid.find(s);
            if (it != sid.end()) return it->second;
            int id = (int)sid.size();
            sid[s] = id;
            sets.push_back(s);
            accept.push_back((bool)s.count(nfa.a));
            tr.push_back({-1, -1});
            return id;
        };

        queue<int> bfsQ;
        bfsQ.push(getId(epsClosure({nfa.s})));

        while (!bfsQ.empty()) {
            int cid = bfsQ.front(); bfsQ.pop();
            for (int c = 0; c < 2; c++) {
                set<int> nxt = epsClosure(move_(sets[cid], c));
                bool isNew = !sid.count(nxt);
                int  nid   = getId(nxt);
                if (isNew) bfsQ.push(nid);
                tr[cid][c] = nid;
            }
        }

        // ── Build transition matrix ───────────────────────────────────────────
        int D = (int)sid.size();
        Mat M(D, vector<long long>(D, 0));
        for (int i = 0; i < D; i++)
            for (int c = 0; c < 2; c++)
                M[i][tr[i][c]]++;   // +1 for each character leading there

        // ── Matrix exponentiation ─────────────────────────────────────────────
        Mat Mn = matpow(M, n);

        // Answer: paths of length n from DFA start (state 0) to any accept state
        long long ans = 0;
        for (int j = 0; j < D; j++)
            if (accept[j])
                ans = (ans + Mn[0][j]) % MOD;

        cout << ans << '\n';
    }
}
