#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);



int main()
{
    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string a_temp_temp;
    vector<string> a_temp = split(rtrim(a_temp_temp));

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        int a_item;
        cin >> a_item;
        a[i] = a_item;
    }
    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; i++) {
        pref[i + 1] = pref[i] + a[i];
    }
    int Np = n + 1;
    vector<int> lgv(Np + 1, 0);
    for (int i = 2; i <= Np; i++) {        lgv[i] = lgv[i / 2] + 1;
    }
    int K = lgv[Np] + 1;
    vector<vector<int>> st(K, vector<int>(Np, 0));
    for (int i = 0; i < Np; i++) {
        st[0][i] = i;
    }
    for (int k = 1; k < K; k++) {
        for (int i = 0; i + (1 << k) <= Np; i++) {
            int x = st[k - 1][i];
            int y = st[k - 1][i + (1 << (k - 1))];
            if (pref[y] > pref[x]) {
                st[k][i] = y;
            } else {
                st[k][i] = x;
            }
        }
    }
    auto rangeMaxIdx = [&](int L, int R) {
        int len = R - L + 1;
        int k = lgv[len];
        int x = st[k][L];
        int y = st[k][R - (1 << k) + 1];
        if (pref[y] > pref[x]) {
            return y;
        }
        return x;
    };
    vector<long long> suffMaxPref(n + 2, LLONG_MIN);
    for (int i = n; i >= 0; i--) {
        suffMaxPref[i] = pref[i];
        if (i + 1 <= n && suffMaxPref[i + 1] > suffMaxPref[i]) {
            suffMaxPref[i] = suffMaxPref[i + 1];
        }
    }
    suffMaxPref[n + 1] = LLONG_MIN;
    const int V = 81;
    const int INF_INT = n + 5;
    vector<int> nxt((n + 1) * V, INF_INT);
    for (int i = n - 1; i >= 0; i--) {
        int base = i * V;
        int baseNext = (i + 1) * V;
        for (int v = 0; v < V; v++) {
            nxt[base + v] = nxt[baseNext + v];
        }
        nxt[base + (a[i] + 40)] = i;
    }
    vector<int> finalInc(n, 0);
    {
        const int NEG = -1000000000;
        int bestStart[81];
        int suffMaxStart[82];
        for (int v = 0; v < V; v++) {
            bestStart[v] = NEG;
        }
        for (int v = 0; v <= V; v++) {
            suffMaxStart[v] = NEG;
        }
        for (int l = n - 1; l >= 0; l--) {
            int xi = a[l] + 40;
            int greater = 0;
            if (xi + 1 < V && suffMaxStart[xi + 1] > greater) {
                greater = suffMaxStart[xi + 1];
            }
            int cand = a[l] + greater;
            if (cand > bestStart[xi]) {
                bestStart[xi] = cand;
                for (int i = xi; i >= 0; i--) {
                    if (cand > suffMaxStart[i]) {
                        suffMaxStart[i] = cand;
                    } else {
                        break;
                    }
                }
            }
            finalInc[l] = suffMaxStart[0];
        }
    }
    long long bestG = LLONG_MIN;
    long long bestLen = LLONG_MAX;
    long long bestCnt = 0;
    const int NEG = -1000000000;
    for (int l = 0; l < n; l++) {
        long long ubAll = suffMaxPref[l + 1] - pref[l] - a[l];
        if (ubAll < bestG) {
            continue;
        }
        int bestArr[81];
        int prefBest[81];
        for (int v = 0; v < V; v++) {
            bestArr[v] = NEG;
            prefBest[v] = NEG;
        }
        int curR = l - 1;
        int curInc = NEG;
        long long bestFL = LLONG_MIN;
        int bestLenL = INT_MAX;
        while (true) {
            int pNext = INF_INT;
            int vNext = -1;
            if (curR + 1 < n) {
                int base = (curR + 1) * V;
                for (int vi = 0; vi < V; vi++) {
                    int p = nxt[base + vi];
                    if (p >= n) {
                        continue;
                    }
                    int pred = 0;
                    if (vi > 0 && prefBest[vi - 1] > pred) {
                        pred = prefBest[vi - 1];
                    }
                    int cand = (vi - 40) + pred;
                    if (cand > bestArr[vi] && p < pNext) {
                        pNext = p;
                        vNext = vi;
                    }
                }
            }
            if (pNext >= n) {
                if (curR >= l) {
                    int idx = rangeMaxIdx(curR + 1, n);
                    long long f = pref[idx] - pref[l] - curInc;
                    int lenCand = idx - l;
                    if (f > bestFL || (f == bestFL && lenCand < bestLenL)) {
                        bestFL = f;
                        bestLenL = lenCand;
                    }
                }
                break;
            }
            if (curR >= l) {
                int idx = rangeMaxIdx(curR + 1, pNext);
                long long f = pref[idx] - pref[l] - curInc;
                int lenCand = idx - l;
                if (f > bestFL || (f == bestFL && lenCand < bestLenL)) {
                    bestFL = f;
                    bestLenL = lenCand;
                }
                long long ubRem = suffMaxPref[pNext + 1] - pref[l] - curInc;
                if (ubRem <= bestFL) {
                    break;
                }
                if (ubRem < bestG) {
                    break;
                }
                if (ubRem == bestG && (long long)(pNext - l + 1) > bestLen) {
                    break;
                }
            }
            int vi = vNext;
            int pred = 0;
            if (vi > 0 && prefBest[vi - 1] > pred) {
                pred = prefBest[vi - 1];
            }
            int cand = (vi - 40) + pred;
            bestArr[vi] = cand;
            for (int i = vi; i < V; i++) {
                if (cand > prefBest[i]) {
                    prefBest[i] = cand;
                } else {
                    break;
                }
            }
            curInc = prefBest[V - 1];
            curR = pNext;
            if (curInc == finalInc[l]) {
                int idx = rangeMaxIdx(curR + 1, n);
                long long f = pref[idx] - pref[l] - curInc;
                int lenCand = idx - l;
                if (f > bestFL || (f == bestFL && lenCand < bestLenL)) {
                    bestFL = f;
                    bestLenL = lenCand;
                }
                break;
            }
        }
        if (bestFL == LLONG_MIN) {
            continue;
        }
        if (bestFL > bestG) {
            bestG = bestFL;
            bestLen = bestLenL;
            bestCnt = 1;
        } else if (bestFL == bestG) {
            if ((long long)bestLenL < bestLen) {
                bestLen = bestLenL;
                bestCnt = 1;
            } else if ((long long)bestLenL == bestLen) {
                bestCnt++;
            }
        }
    }
    cout << bestG << ' ' << bestCnt << '\n';

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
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

vector<string> split(const string &str) {
    vector<string> tokens;

    string::size_type start = 0;
    string::size_type end = 0;

    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));

        start = end + 1;
    }

    tokens.push_back(str.substr(start));

    return tokens;
}
