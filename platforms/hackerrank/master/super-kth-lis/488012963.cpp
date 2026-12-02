#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'superKth' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. LONG_INTEGER k
 *  2. INTEGER_ARRAY a
 */

vector<int> superKth(long k, vector<int> a) {
    const long long INFV = (long long)4000000000000000000LL;
    int n = (int)a.size();
    long long Kcur = (long long)k;
    if (n == 0) {
        vector<int> bad;
        bad.push_back(-1);
        return bad;
    }
    vector<int> vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = (int)vals.size();
    vector<int> comp(n, 0);
    for (int i = 0; i < n; i++) {
        comp[i] = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;
    }
    struct BitMax {
        int n;
        vector<int> bit;
        BitMax(int n = 0) : n(n), bit(n + 1, 0) {
        }
        void update(int idx, int val) {
            for (int i = idx; i <= n; i += i & -i) {
                if (val > bit[i]) {
                    bit[i] = val;
                }
            }
        }
        int query(int idx) {
            int res = 0;
            for (int i = idx; i > 0; i -= i & -i) {
                if (bit[i] > res) {
                    res = bit[i];
                }
            }
            return res;
        }
    };
    struct BitSum {
        int n;
        long long infv;
        vector<long long> bit;
        vector<int> touched;
        BitSum(int n = 0, long long infv = 0) : n(n), infv(infv), bit(n + 1, 0) {
        }
        void add(int idx, long long val) {
            for (int i = idx; i <= n; i += i & -i) {
                if (bit[i] > infv - val) {
                    bit[i] = infv;
                } else {
                    bit[i] += val;
                }
                touched.push_back(i);
            }
        }
        long long query(int idx) {
            long long res = 0;
            for (int i = idx; i > 0; i -= i & -i) {
                if (res > infv - bit[i]) {
                    res = infv;
                } else {
                    res += bit[i];
                }
            }
            return res;
        }
        void clear() {
            for (int i = 0; i < (int)touched.size(); i++) {
                bit[touched[i]] = 0;
            }
            touched.clear();
        }
    };
    vector<int> lenL(n, 0);
    BitMax bit1(m);
    for (int i = 0; i < n; i++) {
        int best = bit1.query(comp[i] - 1);
        lenL[i] = best + 1;
        bit1.update(comp[i], lenL[i]);
    }
    vector<int> lenR(n, 0);
    BitMax bit2(m);
    for (int i = n - 1; i >= 0; i--) {
        int rev = m - comp[i] + 1;
        int best = bit2.query(rev - 1);
        lenR[i] = best + 1;
        bit2.update(rev, lenR[i]);
    }
    int L = 0;
    for (int i = 0; i < n; i++) {
        if (lenL[i] > L) {
            L = lenL[i];
        }
    }
    vector<vector<int>> layers(L + 2);
    for (int i = 0; i < n; i++) {
        if (lenL[i] + lenR[i] - 1 == L) {
            layers[lenL[i]].push_back(i);
        }
    }
    vector<long long> cntR(n, 0);
    for (int i = 0; i < (int)layers[L].size(); i++) {
        cntR[layers[L][i]] = 1;
    }
    BitSum bitSum(m, INFV);
    for (int layer = L - 1; layer >= 1; layer--) {
        vector<int> &curr = layers[layer];
        vector<int> &nxt = layers[layer + 1];
        int p = (int)nxt.size();
        for (int ci = (int)curr.size() - 1; ci >= 0; ci--) {
            int idx = curr[ci];
            while (p > 0 && nxt[p - 1] > idx) {
                p--;
                int j = nxt[p];
                bitSum.add(comp[j], cntR[j]);
            }
            long long totalSum = bitSum.query(m);
            long long prefix = bitSum.query(comp[idx]);
            long long suffix = totalSum - prefix;
            if (suffix < 0) {
                suffix = 0;
            }
            if (suffix > INFV) {
                suffix = INFV;
            }
            cntR[idx] = suffix;
        }
        bitSum.clear();
    }
    long long total = 0;
    for (int i = 0; i < (int)layers[1].size(); i++) {
        long long c = cntR[layers[1][i]];
        if (total > INFV - c) {
            total = INFV;
        } else {
            total += c;
        }
    }
    if (total < Kcur) {
        vector<int> bad;
        bad.push_back(-1);
        return bad;
    }
    vector<vector<int>> layersByValue = layers;
    for (int layer = 1; layer <= L; layer++) {
        sort(layersByValue[layer].begin(), layersByValue[layer].end(), [&](int x, int y) {
            if (a[x] != a[y]) {
                return a[x] < a[y];
            }
            return x < y;
        });
    }
    vector<long long> waysNode(n, 0);
    vector<int> chosenVals(L + 1, 0);
    vector<int> prevChosen;
    long long prevVal = (long long)-4000000000000000000LL;
    for (int layer = 1; layer <= L; layer++) {
        if (layer == 1) {
            for (int i = 0; i < (int)layers[layer].size(); i++) {
                waysNode[layers[layer][i]] = 1;
            }
        } else {
            long long sumPrev = 0;
            int ptr = 0;
            for (int i = 0; i < (int)layers[layer].size(); i++) {
                int idx = layers[layer][i];
                while (ptr < (int)prevChosen.size() && prevChosen[ptr] < idx) {
                    long long w = waysNode[prevChosen[ptr]];
                    if (sumPrev > INFV - w) {
                        sumPrev = INFV;
                    } else {
                        sumPrev += w;
                    }
                    ptr++;
                }
                if ((long long)a[idx] > prevVal) {
                    waysNode[idx] = sumPrev;
                } else {
                    waysNode[idx] = 0;
                }
            }
        }
        vector<int> &byVal = layersByValue[layer];
        int start = 0;
        bool found = false;
        while (start < (int)byVal.size()) {
            int finish = start;
            while (finish < (int)byVal.size() && a[byVal[finish]] == a[byVal[start]]) {
                finish++;
            }
            long long block = 0;
            for (int t = start; t < finish; t++) {
                int idx = byVal[t];
                long long w = waysNode[idx];
                long long c = cntR[idx];
                long long prod = 0;
                if (w != 0 && c != 0) {
                    if (w > INFV / c) {
                        prod = INFV;
                    } else {
                        prod = w * c;
                    }
                }
                if (block > INFV - prod) {
                    block = INFV;
                } else {
                    block += prod;
                }
            }
            if (block == 0) {
                start = finish;
                continue;
            }
            if (Kcur > block) {
                Kcur -= block;
                start = finish;
                continue;
            }
            int chosenValue = a[byVal[start]];
            chosenVals[layer] = chosenValue;
            prevVal = (long long)chosenValue;
            prevChosen.clear();
            for (int t = start; t < finish; t++) {
                int idx = byVal[t];
                if (waysNode[idx] > 0) {
                    prevChosen.push_back(idx);
                }
            }
            found = true;
            break;
        }
        if (!found) {
            vector<int> bad;
            bad.push_back(-1);
            return bad;
        }
    }
    vector<long long> suffixWays(n, 0);
    for (int i = 0; i < (int)layers[L].size(); i++) {
        int idx = layers[L][i];
        if (a[idx] == chosenVals[L]) {
            suffixWays[idx] = 1;
        }
    }
    for (int layer = L - 1; layer >= 1; layer--) {
        vector<int> nextCandidates;
        for (int i = 0; i < (int)layers[layer + 1].size(); i++) {
            int idx = layers[layer + 1][i];
            if (a[idx] == chosenVals[layer + 1]) {
                nextCandidates.push_back(idx);
            }
        }
        long long sumNext = 0;
        int ptr = (int)nextCandidates.size();
        for (int i = (int)layers[layer].size() - 1; i >= 0; i--) {
            int idx = layers[layer][i];
            if (a[idx] != chosenVals[layer]) {
                continue;
            }
            while (ptr > 0 && nextCandidates[ptr - 1] > idx) {
                ptr--;
                long long w = suffixWays[nextCandidates[ptr]];
                if (sumNext > INFV - w) {
                    sumNext = INFV;
                } else {
                    sumNext += w;
                }
            }
            suffixWays[idx] = sumNext;
        }
    }
    vector<int> result;
    int prevIdx = -1;
    for (int layer = 1; layer <= L; layer++) {
        for (int i = 0; i < (int)layers[layer].size(); i++) {
            int idx = layers[layer][i];
            if (a[idx] != chosenVals[layer]) {
                continue;
            }
            if (idx <= prevIdx) {
                continue;
            }
            long long block = suffixWays[idx];
            if (Kcur > block) {
                Kcur -= block;
                continue;
            }
            result.push_back(a[idx]);
            prevIdx = idx;
            break;
        }
    }
    return result;
}
int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    long k = stol(first_multiple_input[1]);

    string a_temp_temp;
    getline(cin, a_temp_temp);

    vector<string> a_temp = split(rtrim(a_temp_temp));

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        int a_item = stoi(a_temp[i]);

        a[i] = a_item;
    }

    vector<int> result = superKth(k, a);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << " ";
        }
    }

    fout << "\n";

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
