#include <bits/stdc++.h>
using namespace std;

const int LCAP = 7;

// Flat open-addressing map uint64 -> vector<int> (linear probing).
struct FlatMap {
    vector<uint64_t> keys;
    vector<vector<int>> vals;
    vector<char> used;
    int mask = 0;
    int cnt = 0;
    FlatMap() = default;
    explicit FlatMap(int pow2) { init(pow2); }
    void init(int pow2) {
        int sz = 1 << pow2;
        keys.assign(sz, 0);
        vals.assign(sz, {});
        used.assign(sz, 0);
        mask = sz - 1;
        cnt = 0;
    }
    void grow() {
        int newSize = (mask + 1) * 2;
        vector<uint64_t> nk(newSize, 0);
        vector<vector<int>> nv(newSize);
        vector<char> nu(newSize, 0);
        int nmask = newSize - 1;
        int ncnt = 0;
        for (int h = 0; h <= mask; h++) {
            if (!used[h] || vals[h].empty()) continue;
            size_t nh = (size_t)mix(keys[h]) & (size_t)nmask;
            while (nu[nh]) nh = (nh + 1) & (size_t)nmask;
            nu[nh] = 1;
            nk[nh] = keys[h];
            nv[nh] = std::move(vals[h]);
            ncnt++;
        }
        keys.swap(nk);
        vals.swap(nv);
        used.swap(nu);
        mask = nmask;
        cnt = ncnt;
    }
    static inline uint64_t mix(uint64_t x) noexcept {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    vector<int>* find(uint64_t key) {
        size_t h = (size_t)mix(key) & (size_t)mask;
        while (true) {
            if (!used[h]) return nullptr;
            if (keys[h] == key) return &vals[h];
            h = (h + 1) & (size_t)mask;
        }
    }
    vector<int>& get(uint64_t key) {
        size_t h = (size_t)mix(key) & (size_t)mask;
        while (true) {
            if (!used[h]) {
                if ((cnt + 1) * 10 > (mask + 1) * 7) {
                    grow();
                    return get(key);
                }
                used[h] = 1;
                keys[h] = key;
                cnt++;
                return vals[h];
            }
            if (keys[h] == key) return vals[h];
            h = (h + 1) & (size_t)mask;
        }
    }
};

int N, Q;
string S;
vector<int> LPF;
vector<int> pos1[26];
vector<int> pos2[676];
vector<int> pos3[17576];
FlatMap posMap[LCAP + 1];

inline uint64_t keyOf(int l, int len) {
    if (len == 1) return (uint64_t)(S[l] - 'a');
    if (len == 2) return (uint64_t)((S[l] - 'a') * 26 + (S[l + 1] - 'a'));
    if (len == 3) return (uint64_t)(((S[l] - 'a') * 26 + (S[l + 1] - 'a')) * 26 + (S[l + 2] - 'a'));
    uint64_t h = 1469598103934665603ULL;
    for (int k = 0; k < len; k++) {
        h ^= (uint64_t)(S[l + k] - 'a' + 1);
        h *= 1099511628211ULL;
    }
    return h;
}

inline vector<int>* findVec(int len, uint64_t key) {
    if (len == 1) return &pos1[key];
    if (len == 2) return &pos2[key];
    if (len == 3) return &pos3[key];
    return posMap[len].find(key);
}

inline vector<int>& getVec(int len, uint64_t key) {
    if (len == 1) return pos1[key];
    if (len == 2) return pos2[key];
    if (len == 3) return pos3[key];
    return posMap[len].get(key);
}

// Is there an occurrence of S[l..l+len) at a position < l? (verified by direct compare)
inline bool occursBefore(int l, int len) {
    vector<int>* v = findVec(len, keyOf(l, len));
    if (!v) return false;
    for (int p : *v) {
        if (p >= l) break;
        if (memcmp(S.data() + p, S.data() + l, len) == 0) return true;
    }
    return false;
}

inline int lcpAt(int a, int b) {
    int mx = min(N - a, N - b);
    int k = 0;
    while (k < mx && S[a + k] == S[b + k]) k++;
    return k;
}

int computeLPF(int l) {
    int maxLen = min(LCAP, N - l);
    int best = 0;
    for (int len = 1; len <= maxLen; len++) {
        if (occursBefore(l, len)) best = len;
        else break;
    }
    if (best == LCAP && N - l > LCAP) {
        vector<int>* v = findVec(LCAP, keyOf(l, LCAP));
        if (v) {
            for (int p : *v) {
                if (p >= l) break;
                if (memcmp(S.data() + p, S.data() + l, LCAP) == 0) {
                    best = max(best, lcpAt(p, l));
                }
            }
        }
    }
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N >> Q)) return 0;
    cin >> S;
    for (int len = 4; len <= LCAP; len++) posMap[len].init(18);
    LPF.assign(N, 0);
    long long sumLPF = 0;
    vector<int> bigList;
    for (int l = 0; l < N; l++) {
        LPF[l] = computeLPF(l);
        sumLPF += LPF[l];
        if (LPF[l] >= LCAP) bigList.push_back(l);
        for (int len = 1; len <= LCAP && l + len <= N; len++) {
            getVec(len, keyOf(l, len)).push_back(l);
        }
    }
    long long total = (long long)N * (N + 1) / 2;
    vector<int> mark(N, 0);
    int curMark = 0;
    vector<int> cand;
    struct Ch { int i, len; uint64_t oldKey, newKey; };
    vector<Ch> changes;
    string out;
    out.reserve(Q * 12);
    for (int qq = 0; qq < Q; qq++) {
        int P; char C;
        cin >> P >> C;
        int p = P - 1;
        if (S[p] != C) {
            changes.clear();
            for (int len = 1; len <= LCAP; len++) {
                int lo = max(0, p - len + 1);
                int hi = min(p, N - len);
                for (int i = lo; i <= hi; i++) {
                    changes.push_back({i, len, keyOf(i, len), 0});
                }
            }
            cand.clear();
            curMark++;
            auto addCand = [&](int l) {
                if (l < 0 || l >= N) return;
                if (mark[l] != curMark) { mark[l] = curMark; cand.push_back(l); }
            };
            // decrease candidates (old string/buckets): LPF[l] drops only if every
            // old occurrence of pattern(l,len) before l is a changed start being removed.
            // That l is the first non-changed verified occurrence after a changed prefix.
            for (auto& ch : changes) {
                vector<int>* v = findVec(ch.len, ch.oldKey);
                if (!v) continue;
                int lo = max(0, p - ch.len + 1);
                int hi = min(p, N - ch.len);
                bool sawChanged = false;
                for (int pos : *v) {
                    if (memcmp(S.data() + pos, S.data() + ch.i, ch.len) != 0) continue;
                    if (pos >= lo && pos <= hi) { sawChanged = true; continue; }
                    if (sawChanged && LPF[pos] == ch.len) addCand(pos);
                    break;
                }
            }
            S[p] = C;
            for (auto& ch : changes) ch.newKey = keyOf(ch.i, ch.len);
            // apply map updates
            for (auto& ch : changes) {
                vector<int>& v = getVec(ch.len, ch.oldKey);
                auto it = lower_bound(v.begin(), v.end(), ch.i);
                if (it != v.end() && *it == ch.i) v.erase(it);
                vector<int>& w = getVec(ch.len, ch.newKey);
                w.insert(lower_bound(w.begin(), w.end(), ch.i), ch.i);
            }
            // increase candidates (new buckets): only the first non-changed verified
            // occurrence of the new pattern can gain an earlier occurrence.
            for (auto& ch : changes) {
                vector<int>* v = findVec(ch.len, ch.newKey);
                if (!v) continue;
                int lo = max(0, p - ch.len + 1);
                int hi = min(p, N - ch.len);
                for (int pos : *v) {
                    if (pos >= lo && pos <= hi) continue;
                    if (memcmp(S.data() + pos, S.data() + ch.i, ch.len) != 0) continue;
                    if (pos > ch.i && LPF[pos] == ch.len - 1) addCand(pos);
                    break;
                }
            }
            for (int l = max(0, p - LCAP); l <= p; l++) addCand(l);
            for (int l : bigList) addCand(l);
            vector<int> newBig;
            for (int l : cand) {
                int nv = computeLPF(l);
                sumLPF += nv - LPF[l];
                LPF[l] = nv;
                if (nv >= LCAP) newBig.push_back(l);
            }
            bigList.swap(newBig);
        }
        out += to_string(total - sumLPF);
        out += '\n';
    }
    cout << out;
    return 0;
}
