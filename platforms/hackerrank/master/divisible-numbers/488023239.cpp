#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'divisibleNumbers' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER n as parameter.
 */

int divisibleNumbers(int n) {
    if (n == 1) {
        return 1;
    }
    int ub = 300000;
    {
        vector<char> present0(n, 0);
        int pw = 1 % n;
        int rr = 0;
        for (int L = 1; L <= 300000; L++) {
            for (int c = 1; c <= 8; c++) {
                present0[(c * pw) % n] = 1;
            }
            rr += pw;
            if (rr >= n) {
                rr -= n;
            }
            pw = (pw * 10) % n;
            int tr = (n - rr) % n;
            if (tr == 0 || present0[tr]) {
                ub = L;
                break;
            }
        }
    }
    const int MAXNEED = min(ub, 2000);
    const int MAXL = min(ub, 2000);
    vector<pair<int, int>> states;
    unordered_map<long long, int> idmap;
    auto keyOf = [&](int P, int S) -> long long {
        return ((long long)P << 32) | (unsigned int)S;
    };
    states.push_back(make_pair(1, 0));
    idmap[keyOf(1, 0)] = 0;
    for (size_t i = 0; i < states.size(); i++) {
        int P = states[i].first;
        int S = states[i].second;
        for (int d = 2; d <= 9; d++) {
            int nP = P * d;
            int nS = S + d - 1;
            if (nP - nS > MAXNEED) {
                continue;
            }
            long long k = keyOf(nP, nS);
            if (idmap.find(k) == idmap.end()) {
                idmap[k] = (int)states.size();
                states.push_back(make_pair(nP, nS));
            }
        }
    }
    sort(states.begin(), states.end(), [](const pair<int, int> &a, const pair<int, int> &b) {
        if (a.first != b.first) {
            return a.first > b.first;
        }
        return a.second > b.second;
    });
    idmap.clear();
    int NS = (int)states.size();
    vector<int> needArr(NS, 0);
    for (int i = 0; i < NS; i++) {
        idmap[keyOf(states[i].first, states[i].second)] = i;
        needArr[i] = states[i].first - states[i].second;
    }
    vector<array<int, 9>> trans(NS);
    for (int i = 0; i < NS; i++) {
        for (int c = 0; c <= 8; c++) {
            trans[i][c] = -1;
        }
        int P = states[i].first;
        int S = states[i].second;
        for (int c = 1; c <= 8; c++) {
            int d = c + 1;
            int nP = P * d;
            int nS = S + c;
            auto it = idmap.find(keyOf(nP, nS));
            if (it != idmap.end()) {
                trans[i][c] = it->second;
            }
        }
    }
    int W = (n + 63) / 64;
    unsigned long long lastMask = (n % 64 == 0) ? ~0ULL : ((1ULL << (n % 64)) - 1ULL);
    vector<unsigned long long> dp((size_t)NS * W, 0ULL);
    vector<char> active(NS, 0);
    vector<char> saturated(NS, 0);
    int startId = idmap[keyOf(1, 0)];
    dp[(size_t)startId * W] = 1ULL;
    active[startId] = 1;
    auto rotateOr = [&](int dstId, int srcId, int shift) {
        unsigned long long *dst = &dp[(size_t)dstId * W];
        unsigned long long *src = &dp[(size_t)srcId * W];
        if (shift == 0) {
            for (int i = 0; i < W; i++) {
                dst[i] |= src[i];
            }
            return;
        }
        int wordShift = shift >> 6;
        int bitShift = shift & 63;
        for (int i = W - 1; i >= 0; i--) {
            unsigned long long val = 0ULL;
            int srcIdx = i - wordShift;
            if (srcIdx >= 0) {
                val = src[srcIdx] << bitShift;
                if (bitShift && srcIdx > 0) {
                    val |= src[srcIdx - 1] >> (64 - bitShift);
                }
            }
            dst[i] |= val;
        }
        int s2 = n - shift;
        int wordShift2 = s2 >> 6;
        int bitShift2 = s2 & 63;
        for (int i = 0; i < W; i++) {
            unsigned long long val = 0ULL;
            int srcIdx = i + wordShift2;
            if (srcIdx < W) {
                val = src[srcIdx] >> bitShift2;
                if (bitShift2 && srcIdx + 1 < W) {
                    val |= src[srcIdx + 1] << (64 - bitShift2);
                }
            }
            dst[i] |= val;
        }
        dst[W - 1] &= lastMask;
    };
    auto checkSaturated = [&](int id) -> bool {
        unsigned long long *bits = &dp[(size_t)id * W];
        for (int i = 0; i < W - 1; i++) {
            if (bits[i] != ~0ULL) {
                return false;
            }
        }
        return bits[W - 1] == lastMask;
    };
    int pow10 = 1 % n;
    int R = 0;
    for (int L = 1; L <= MAXL; L++) {
        for (int i = 0; i < NS; i++) {
            if (!active[i]) {
                continue;
            }
            for (int c = 1; c <= 8; c++) {
                int tgt = trans[i][c];
                if (tgt < 0 || saturated[tgt]) {
                    continue;
                }
                if (saturated[i]) {
                    unsigned long long *dst = &dp[(size_t)tgt * W];
                    for (int w = 0; w < W - 1; w++) {
                        dst[w] = ~0ULL;
                    }
                    dst[W - 1] = lastMask;
                    saturated[tgt] = 1;
                    active[tgt] = 1;
                    continue;
                }
                  int shift = (c * pow10) % n;
                  rotateOr(tgt, i, shift);
                  active[tgt] = 1;
                  if ((L & 31) == 0 && checkSaturated(tgt)) {
                      saturated[tgt] = 1;
                  }
              }
          }
          R += pow10;
        if (R >= n) {
            R -= n;
        }
        pow10 = (pow10 * 10) % n;
        int targetRem = (n - R) % n;
        int wordIdx = targetRem >> 6;
        int bitIdx = targetRem & 63;
        for (int i = 0; i < NS; i++) {
            if (!active[i] || needArr[i] > L) {
                continue;
            }
            if (saturated[i]) {
                return L;
            }
            unsigned long long word = dp[(size_t)i * W + wordIdx];
            if ((word >> bitIdx) & 1ULL) {
                return L;
            }
        }
    }
    vector<char> present(n, 0);
    pow10 = 1 % n;
    R = 0;
    for (int L = 1; L <= 300000; L++) {
        for (int c = 1; c <= 8; c++) {
            present[(c * pow10) % n] = 1;
        }
        R += pow10;
        if (R >= n) {
            R -= n;
        }
        pow10 = (pow10 * 10) % n;
        int targetRem = (n - R) % n;
        if (targetRem == 0 || present[targetRem]) {
            return L;
        }
    }
    return MAXL;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    int result = divisibleNumbers(n);

    fout << result << "\n";

    fout.close();

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
        s.end()
    );

    return s;
}
