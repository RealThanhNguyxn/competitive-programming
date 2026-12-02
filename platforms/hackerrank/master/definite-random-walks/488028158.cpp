#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);



int main()
{
    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);
    int k = stoi(first_multiple_input[2]);

    string f_temp_temp;

    vector<string> f_temp = split(rtrim(f_temp_temp));

    vector<int> f(n);
    for (int i = 0; i < n; i++) {
        int f_item;
        cin >> f_item;
        f[i] = f_item;
    }

    string p_temp_temp;

    vector<string> p_temp = split(rtrim(p_temp_temp));    vector<int> p(m);

    for (int i = 0; i < m; i++) {
        int p_item;
        cin >> p_item;        p[i] = p_item;
    }

    const int MOD = 998244353;
    const int PRIMITIVE = 3;
    struct NTTops {
        static long long modpow(long long a, long long e) {
            long long r = 1;
            while (e > 0) {
                if (e & 1) {
                    r = r * a % 998244353LL;
                }
                a = a * a % 998244353LL;
                e >>= 1;
            }
            return r;
        }
        static void ntt(vector<int> & a, bool invert) {
            int n = (int)a.size();
            for (int i = 1, j = 0; i < n; i++) {
                int bit = n >> 1;
                for (; j & bit; bit >>= 1) {
                    j ^= bit;
                }
                j ^= bit;
                if (i < j) {
                    swap(a[i], a[j]);
                }
            }
            for (int len = 2; len <= n; len <<= 1) {
                long long wlen = modpow(3, (998244353LL - 1) / len);
                if (invert) {
                    wlen = modpow(wlen, 998244353LL - 2);
                }
                for (int i = 0; i < n; i += len) {
                    long long w = 1;
                    for (int j = 0; j < len / 2; j++) {
                        int u = a[i + j];
                        int v = (int)(a[i + j + len / 2] * w % 998244353LL);
                        a[i + j] = u + v < 998244353 ? u + v : u + v - 998244353;
                        a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + 998244353;
                        w = w * wlen % 998244353LL;
                    }
                }
            }
            if (invert) {
                long long nInv = modpow(n, 998244353LL - 2);
                for (int i = 0; i < n; i++) {
                    a[i] = (int)(a[i] * nInv % 998244353LL);
                }
            }
        }
        static vector<int> multiply(const vector<int> & a, const vector<int> & b) {
        if (!a.empty() && !b.empty() && (long long)a.size() * (long long)b.size() <= 4096) {
            vector<int> res(a.size() + b.size() - 1, 0);
            for (size_t i = 0; i < a.size(); i++) {
                if (a[i] == 0) {
                    continue;
                }
                for (size_t j = 0; j < b.size(); j++) {
                    res[i + j] = (res[i + j] + (long long)a[i] * b[j]) % 998244353LL;
                }
            }
            return res;
        }
            if (a.empty() || b.empty()) {
                return vector<int>();
            }
            int n1 = (int)a.size();
            int n2 = (int)b.size();
            int n = 1;
            while (n < n1 + n2 - 1) {
                n <<= 1;
            }
            vector<int> fa(a.begin(), a.end());
            vector<int> fb(b.begin(), b.end());
            fa.resize(n);
            fb.resize(n);
            ntt(fa, false);
            ntt(fb, false);
            for (int i = 0; i < n; i++) {
                fa[i] = (int)((long long)fa[i] * fb[i] % 998244353LL);
            }
            ntt(fa, true);
            fa.resize(n1 + n2 - 1);
            return fa;
        }
        static vector<int> multiplyTrunc(const vector<int> & a, const vector<int> & b, int need) {
            vector<int> r = multiply(a, b);
            if ((int)r.size() > need) {
                r.resize(need);
            }
            return r;
        }
        static vector<int> multiplyCyclic(const vector<int> & a, const vector<int> & b, int L) {
        if (L == 1) {
            return vector<int>{(int)((long long)a[0] * b[0] % 998244353LL)};
        }
        if (L <= 70) {
            vector<int> res(L, 0);
            for (int i = 0; i < L; i++) {
                if (a[i] == 0) {
                    continue;
                }
                for (int j = 0; j < L; j++) {
                    int idx = i + j;
                    if (idx >= L) {
                        idx -= L;
                    }
                    res[idx] = (res[idx] + (long long)a[i] * b[j]) % 998244353LL;
                }
            }
            return res;
        }
            vector<int> r = multiply(a, b);
            vector<int> res(L, 0);
            for (int i = 0; i < (int)r.size(); i++) {
                int idx = i % L;
                res[idx] += r[i];
                if (res[idx] >= 998244353) {
                    res[idx] -= 998244353;
                }
            }
            return res;
        }
    };
    for (int i = 0; i < n; i++) {
        f[i]--;
    }
    vector<int> indeg(n, 0);
    for (int i = 0; i < n; i++) {
        indeg[f[i]]++;
    }
    vector<int> removedOrder;
    removedOrder.reserve(n);
    vector<int> queueArr;
    queueArr.reserve(n);
    for (int i = 0; i < n; i++) {
        if (indeg[i] == 0) {
            queueArr.push_back(i);
        }
    }
    vector<char> isCycle(n, 1);
    size_t qhead = 0;
    while (qhead < queueArr.size()) {
        int u = queueArr[qhead++];
        isCycle[u] = 0;
        removedOrder.push_back(u);
        int v = f[u];
        indeg[v]--;
        if (indeg[v] == 0) {
            queueArr.push_back(v);
        }
    }
    vector<int> depthArr(n, 0);
    vector<int> cycleId(n, -1);
    vector<int> cyclePos(n, -1);
    vector<int> entryPos(n, -1);
    vector<vector<int>> cycles;
    for (int i = 0; i < n; i++) {
        if (isCycle[i] && cycleId[i] == -1) {
            vector<int> cyc;
            int u = i;
            while (cycleId[u] == -1) {
                cycleId[u] = (int)cycles.size();
                cyclePos[u] = (int)cyc.size();
                entryPos[u] = (int)cyc.size();
                cyc.push_back(u);
                u = f[u];
            }
            cycles.push_back(cyc);
        }
    }
    for (int idx = (int)removedOrder.size() - 1; idx >= 0; idx--) {
        int u = removedOrder[idx];
        int v = f[u];
        depthArr[u] = depthArr[v] + 1;
        cycleId[u] = cycleId[v];
        entryPos[u] = entryPos[v];
    }
    int maxDepth = 0;
    for (int i = 0; i < n; i++) {
        if (depthArr[i] > maxDepth) {
            maxDepth = depthArr[i];
        }
    }
    vector<int> basePoly(p.begin(), p.end());
    vector<int> Tdist;
    {
        int need = maxDepth + 1;
        vector<int> res(1, 1);
        vector<int> base = basePoly;
        if ((int)base.size() > need) {
            base.resize(need);
        }
        int expk = k;
        while (expk > 0) {
            if (expk & 1) {
                res = NTTops::multiplyTrunc(res, base, need);
            }
            expk >>= 1;
            if (expk) {
                base = NTTops::multiplyTrunc(base, base, need);
            }
        }
        Tdist.assign(need, 0);
        for (int i = 0; i < (int)res.size() && i < need; i++) {
            Tdist[i] = res[i];
        }
    }
    vector<vector<int>> revTree(n);
    for (int i = 0; i < n; i++) {
        if (!isCycle[i]) {
            revTree[f[i]].push_back(i);
        }
    }
    vector<int> parentArr(n, -1);
    vector<int> orderBFS;
    orderBFS.reserve(n);
    for (int i = 0; i < n; i++) {
        if (isCycle[i]) {
            orderBFS.push_back(i);
        }
    }
    for (size_t idx = 0; idx < orderBFS.size(); idx++) {
        int u = orderBFS[idx];
        for (int v : revTree[u]) {
            parentArr[v] = u;
            orderBFS.push_back(v);
        }
    }
    vector<int> subSize(n, 1);
    vector<int> heavyChild(n, -1);
    for (int idx = (int)orderBFS.size() - 1; idx >= 0; idx--) {
        int u = orderBFS[idx];
        int best = 0;
        for (int v : revTree[u]) {
            subSize[u] += subSize[v];
            if (subSize[v] > best) {
                best = subSize[v];
                heavyChild[u] = v;
            }
        }
    }
    vector<int> headArr(n, -1);
    vector<vector<int>> paths;
    vector<int> stackHeads;
    for (int i = 0; i < n; i++) {
        if (isCycle[i]) {
            stackHeads.push_back(i);
        }
    }
    while (!stackHeads.empty()) {
        int start = stackHeads.back();
        stackHeads.pop_back();
        vector<int> path;
        int u = start;
        while (u != -1) {
            headArr[u] = start;
            path.push_back(u);
            for (int v : revTree[u]) {
                if (v != heavyChild[u]) {
                    stackHeads.push_back(v);
                }
            }
            u = heavyChild[u];
        }
        paths.push_back(path);
    }
    sort(paths.begin(), paths.end(), [&](const vector<int> & A, const vector<int> & B) {
        return depthArr[A[0]] > depthArr[B[0]];
    });
    vector<long long> answerNum(n, 0);
    vector<vector<int>> Astore(n);
    const int BLOCK = 2000;
    for (auto & path : paths) {
        int len = (int)path.size();
        vector<vector<int>> lightHist(len);
        for (int i = 0; i < len; i++) {
            int u = path[i];
            int maxR = 0;
            for (int v : revTree[u]) {                if (v != heavyChild[u]) {
                    int sz = (int)Astore[v].size();
                    if (sz > maxR) {
                        maxR = sz;
                    }
                }
            }
            vector<int> hist(maxR + 1, 0);
            hist[0] = 1;
            for (int v : revTree[u]) {
                if (v != heavyChild[u]) {
                    for (int r = 0; r < (int)Astore[v].size(); r++) {
                        hist[r + 1] += Astore[v][r];
                        if (hist[r + 1] >= MOD) {
                            hist[r + 1] -= MOD;
                        }
                    }
                    Astore[v].clear();
                    Astore[v].shrink_to_fit();
                }
            }
            lightHist[i] = hist;
        }
        vector<long long> Bval(len, 0);
        int maxLightR = 0;
        for (int i = 0; i < len; i++) {
            if ((int)lightHist[i].size() - 1 > maxLightR) {
                maxLightR = (int)lightHist[i].size() - 1;
            }
        }
        int suffSize = len + maxLightR + 1;
        vector<int> Suff(suffSize, 0);
        if (len <= 200) {
            for (int i = 0; i < len; i++) {
                long long sum = 0;
                for (int j = i; j < len; j++) {
                    for (int r = 0; r < (int)lightHist[j].size(); r++) {
                        int t = r + j - i;
                        if (t <= maxDepth && lightHist[j][r] != 0 && Tdist[t] != 0) {
                            sum += (long long)lightHist[j][r] * Tdist[t] % MOD;
                            if (sum >= (1LL << 62)) {                                sum %= MOD;
                            }
                        }
                    }
                }
                Bval[i] = sum % MOD;
            }
            for (int j = 0; j < len; j++) {
                for (int r = 0; r < (int)lightHist[j].size(); r++) {
                    Suff[j + r] += lightHist[j][r];
                    if (Suff[j + r] >= MOD) {
                        Suff[j + r] -= MOD;
                    }
                }
            }
        } else {
            int blockEnd = len;
            while (blockEnd > 0) {
                int blockStart = blockEnd - BLOCK;
                if (blockStart < 0) {
                    blockStart = 0;
                }
                vector<long long> suffixContrib(len, 0);
                bool hasSuffix = false;
                for (int q = 0; q < suffSize; q++) {
                    if (Suff[q] != 0) {
                        hasSuffix = true;
                        break;
                    }
                }
                if (hasSuffix) {
                    vector<int> Ar(suffSize);
                    for (int q = 0; q < suffSize; q++) {
                        Ar[q] = Suff[suffSize - 1 - q];
                    }
                    vector<int> conv = NTTops::multiply(Ar, Tdist);
                    for (int i = blockStart; i < blockEnd; i++) {
                        int idxc = suffSize - 1 - i;
                        if (idxc >= 0 && idxc < (int)conv.size()) {
                            suffixContrib[i] = conv[idxc];
                        }
                    }
                }
                for (int i = blockStart; i < blockEnd; i++) {
                    long long sum = suffixContrib[i];
                    for (int j = i; j < blockEnd; j++) {
                        for (int r = 0; r < (int)lightHist[j].size(); r++) {
                            int t = r + j - i;
                            if (t <= maxDepth && lightHist[j][r] != 0 && Tdist[t] != 0) {
                                sum += (long long)lightHist[j][r] * Tdist[t] % MOD;
                                if (sum >= (1LL << 62)) {
                                    sum %= MOD;
                                }
                            }
                        }
                    }
                    Bval[i] = sum % MOD;
                }
                for (int j = blockStart; j < blockEnd; j++) {
                    for (int r = 0; r < (int)lightHist[j].size(); r++) {
                        Suff[j + r] += lightHist[j][r];
                        if (Suff[j + r] >= MOD) {
                            Suff[j + r] -= MOD;
                        }
                    }
                }
                blockEnd = blockStart;
            }
        }
        for (int i = 0; i < len; i++) {
            answerNum[path[i]] = Bval[i];
        }
        int headNode = path[0];
        int lastNonZero = suffSize - 1;
        while (lastNonZero > 0 && Suff[lastNonZero] == 0) {
            lastNonZero--;
        }
        Suff.resize(lastNonZero + 1);
        Astore[headNode] = Suff;
    }
    vector<vector<int>> nodesByCycle(cycles.size());
    for (int i = 0; i < n; i++) {
        nodesByCycle[cycleId[i]].push_back(i);
    }
    unordered_map<int, vector<int>> cycCache;
    for (size_t ci = 0; ci < cycles.size(); ci++) {
        auto & cyc = cycles[ci];
        int L = (int)cyc.size();
        vector<int> cycDist(L, 0);
        auto itCache = cycCache.find(L);
        if (itCache != cycCache.end()) {
            cycDist = itCache->second;
        } else {
        vector<int> cycBase(L, 0);
        for (int j = 0; j < m; j++) {
            int idx = j % L;
            cycBase[idx] += p[j];
            if (cycBase[idx] >= MOD) {
                cycBase[idx] -= MOD;
            }
        }
        cycDist.assign(L, 0);
        {
            vector<int> res(L, 0);
            res[0] = 1;
            vector<int> base = cycBase;
            int expk = k;
            while (expk > 0) {
                if (expk & 1) {
                    res = NTTops::multiplyCyclic(res, base, L);
                }
                expk >>= 1;
                if (expk) {
                    base = NTTops::multiplyCyclic(base, base, L);
                }
            }
            cycDist = res;
        }
        cycCache[L] = cycDist;
        }
        auto & compNodes = nodesByCycle[ci];
        vector<int> cntTotal(L, 0);
        static vector<int> shiftArr;
        if ((int)shiftArr.size() < n) {
            shiftArr.assign(n, 0);
        }
        int compMaxDepth = 0;
        for (int u : compNodes) {
            int sh = (depthArr[u] - entryPos[u]) % L;
            if (sh < 0) {
                sh += L;
            }
            shiftArr[u] = sh;            cntTotal[sh]++;
            if (depthArr[u] > compMaxDepth) {
                compMaxDepth = depthArr[u];
            }
        }
        vector<long long> cycleAns(L, 0);
        {
            vector<int> Aext(2 * L, 0);
            for (int s = 0; s < 2 * L; s++) {
                Aext[s] = cntTotal[s % L];
            }
            vector<int> Br(L, 0);
            for (int s = 0; s < L; s++) {
                Br[s] = cycDist[L - 1 - s];
            }
            vector<int> conv = NTTops::multiply(Aext, Br);
            for (int pv = 0; pv < L; pv++) {
                int baseIdx = (L - pv) % L;
                int idxc = baseIdx + L - 1;
                if (idxc >= 0 && idxc < (int)conv.size()) {
                    cycleAns[pv] = conv[idxc];
                }
            }
        }
        if (compMaxDepth > 0) {
            vector<vector<int>> nodesByDepth(compMaxDepth + 1);
            for (int u : compNodes) {
                if (depthArr[u] > 0) {
                    nodesByDepth[depthArr[u]].push_back(u);
                }
            }
            vector<int> Hcur(L, 0);
            for (int u : compNodes) {
                if (depthArr[u] > 0) {
                    Hcur[shiftArr[u]]++;
                }
            }
            const int CBLOCK = 2000;
            int blockL = 0;
            while (blockL < compMaxDepth) {                int blockR = blockL + CBLOCK;
                if (blockR > compMaxDepth) {
                    blockR = compMaxDepth;
                }
                int bsz = blockR - blockL;
                vector<int> Aext(L + bsz, 0);
                for (int s = 0; s < L + bsz; s++) {
                    Aext[s] = Hcur[s % L];
                }
                vector<int> Br(bsz, 0);
                for (int s = 0; s < bsz; s++) {
                    Br[s] = Tdist[blockR - 1 - s];
                }
                vector<int> conv;
                if ((long long)L * bsz <= 200000LL) {
                    for (int t = blockL; t < blockR; t++) {
                        for (int pv = 0; pv < L; pv++) {
                            int idxh = (t - pv) % L;
                            if (idxh < 0) {
                                idxh += L;
                            }
                            cycleAns[pv] -= (long long)Tdist[t] * Hcur[idxh] % MOD;
                        }
                    }
                } else {
                    conv = NTTops::multiply(Aext, Br);
                }
                for (int pv = 0; pv < L; pv++) {
                    int baseIdx = (blockL - pv) % L;
                    if (baseIdx < 0) {
                        baseIdx += L;
                    }                    int idxc = baseIdx + bsz - 1;
                    if (idxc >= 0 && idxc < (int)conv.size()) {
                        cycleAns[pv] -= conv[idxc];
                    }
                }
                for (int d = blockL + 1; d <= blockR; d++) {
                    if (d > compMaxDepth) {
                        break;
                    }
                    for (int u : nodesByDepth[d]) {
                        int sh = shiftArr[u];
                        for (int t = d; t < blockR; t++) {
                            int pv = (t - sh) % L;
                            if (pv < 0) {
                                pv += L;
                            }
                            cycleAns[pv] += Tdist[t];
                        }
                    }
                }
                for (int d = blockL + 1; d <= blockR; d++) {
                    if (d > compMaxDepth) {
                        break;
                    }
                    for (int u : nodesByDepth[d]) {
                        Hcur[shiftArr[u]]--;
                    }
                }
                blockL = blockR;
            }
        }
        for (int pv = 0; pv < L; pv++) {
            long long val = cycleAns[pv] % MOD;
            if (val < 0) {
                val += MOD;
            }
            answerNum[cyc[pv]] = val;
        }
    }
    long long invN = NTTops::modpow(n, MOD - 2);
    string out;
    out.reserve(n * 4);
    for (int i = 0; i < n; i++) {
        long long ans = answerNum[i] % MOD * invN % MOD;
        out += to_string(ans);
        out.push_back('\n');
    }
    cout << out;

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
