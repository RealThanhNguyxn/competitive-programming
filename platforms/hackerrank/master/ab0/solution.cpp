#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER p
 *  2. STRING s
 *  3. 2D_INTEGER_ARRAY queries
 */

vector<long long> solve(int p, string s, vector<vector<int>> queries) {
    int N = (int)s.size();
    int M = N + 1;
    int Q = (int)queries.size();
    vector<long long> ans(Q);
    if (N == 0 || Q == 0) {
        return ans;
    }
    vector<int> dig(N);
    for (int i = 0; i < N; i++) {
        dig[i] = s[i] - '0';
    }
    long long P = p;
    long long tempP = P;
    int cnt2 = 0;
    while (tempP % 2 == 0) {
        tempP /= 2;
        cnt2++;
    }
    int cnt5 = 0;
    while (tempP % 5 == 0) {
        tempP /= 5;
        cnt5++;
    }
    long long P2 = tempP;
    long long P1 = P / P2;
    int K = cnt2 > cnt5 ? cnt2 : cnt5;
    int T = K > 1 ? K : 1;
    vector<int> A1(M, 0);
    vector<long long> pow10_1(K + 1, 1);
    if (P1 > 1) {
        for (int i = 0; i < N; i++) {
            A1[i + 1] = (int)((A1[i] * 10LL + dig[i]) % P1);
        }
        pow10_1[0] = 1 % P1;
        for (int i = 1; i <= K; i++) {
            pow10_1[i] = pow10_1[i - 1] * 10 % P1;
        }
    }
    vector<char> goodEnd(M, 0);
    if (P1 == 1) {
        for (int i = 0; i < M; i++) {
            goodEnd[i] = 1;
        }
    } else {
        for (int v = K; v < M; v++) {
            long long val = (A1[v] - A1[v - K] * pow10_1[K]) % P1;
            if (val < 0) {
                val += P1;
            }
            goodEnd[v] = (val == 0);
        }
    }
    vector<char> shortGood((size_t)M * T, 0);
    if (T > 1 && P1 > 1) {
        for (int u = 0; u < N; u++) {
            long long val = 0;
            for (int len = 1; len < T; len++) {
                int v = u + len;
                if (v > N) {
                    break;
                }
                val = (val * 10 + dig[v - 1]) % P1;
                shortGood[(size_t)u * T + len] = (val == 0);
            }
        }
    }
    vector<int> B2(M, 0);
    if (P2 > 1) {
        long long old_r = 10;
        long long r = P2;
        long long old_s = 1;
        long long ss = 0;
        while (r != 0) {
            long long qq = old_r / r;
            long long tmp = r;
            r = old_r - qq * r;
            old_r = tmp;
            tmp = ss;
            ss = old_s - qq * ss;
            old_s = tmp;
        }
        long long inv10 = old_s % P2;
        if (inv10 < 0) {
            inv10 += P2;
        }
        long long A2cur = 0;
        long long powInv = 1;
        B2[0] = 0;
        for (int i = 0; i < N; i++) {
            A2cur = (A2cur * 10 + dig[i]) % P2;
            powInv = powInv * inv10 % P2;
            B2[i + 1] = (int)(A2cur * powInv % P2);
        }
    }
    vector<int> vals = B2;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    vector<int> comp(M);
    for (int i = 0; i < M; i++) {
        comp[i] = lower_bound(vals.begin(), vals.end(), B2[i]) - vals.begin();
    }
    int D = (int)vals.size();
    struct Qry {
        int l;
        int r;
        int idx;
        long long ord;
    };
    struct Hilbert {
        static long long calc(int x, int y, int pow = 17, int rot = 0) {
            if (pow == 0) {
                return 0;
            }
            int h = 1 << (pow - 1);
            int seg = (x < h ? (y < h ? 0 : 3) : (y < h ? 1 : 2));
            seg = (seg + rot) & 3;
            const int rotateDelta[4] = {3, 0, 0, 1};
            int nx = x & (h - 1);
            int ny = y & (h - 1);
            int nrot = (rot + rotateDelta[seg]) & 3;
            long long subSquareSize = 1LL << (2 * pow - 2);
            long long ansSub = calc(nx, ny, pow - 1, nrot);
            long long add = seg * subSquareSize;
            if (seg == 1 || seg == 2) {
                add += ansSub;
            } else {
                add += subSquareSize - ansSub - 1;
            }
            return add;
        }
    };
    vector<Qry> qs(Q);
    for (int i = 0; i < Q; i++) {
        int L = queries[i][0] - 1;
        int Rr = queries[i][1];
        if (L < 0) {
            L = 0;
        }
        if (Rr > N) {
            Rr = N;
        }
        qs[i].l = L;
        qs[i].r = Rr;
        qs[i].idx = i;
        qs[i].ord = Hilbert::calc(L, Rr);
    }
    sort(qs.begin(), qs.end(), [](const Qry &u, const Qry &v) {
        return u.ord < v.ord;
    });
    vector<int> freqB(D, 0);
    vector<int> freqGood(D, 0);
    long long curAns = 0;
    int curL = 0;
    int curR = -1;
    auto countLeft = [&](int x) -> long long {
        int c = comp[x];
        long long goodTotal = freqGood[c];
        long long goodInShort = 0;
        long long shortCnt = 0;
        int shortEnd = x + T - 1;
        if (shortEnd > curR) {
            shortEnd = curR;
        }
        for (int y = x + 1; y <= shortEnd; y++) {
            if (comp[y] == c) {
                if (goodEnd[y]) {
                    goodInShort++;
                }
                if (T > 1 && shortGood[(size_t)x * T + (y - x)]) {
                    shortCnt++;
                }
            }
        }
        return (goodTotal - goodInShort) + shortCnt;
    };
    auto countRight = [&](int x) -> long long {
        int c = comp[x];
        int shortStart = x - T + 1;
        if (shortStart < curL) {
            shortStart = curL;
        }
        long long compInShort = 0;
        long long shortCnt = 0;
        for (int y = shortStart; y <= x - 1; y++) {
            if (comp[y] == c) {
                compInShort++;
                if (T > 1 && shortGood[(size_t)y * T + (x - y)]) {
                    shortCnt++;
                }
            }
        }
        long long longCnt = 0;
        if (goodEnd[x]) {
            longCnt = (long long)freqB[c] - compInShort;
        }
        return longCnt + shortCnt;
    };
    auto addLeft = [&](int x) {
        curAns += countLeft(x);
        freqB[comp[x]]++;
        if (goodEnd[x]) {
            freqGood[comp[x]]++;
        }
    };
    auto addRight = [&](int x) {
        curAns += countRight(x);
        freqB[comp[x]]++;
        if (goodEnd[x]) {
            freqGood[comp[x]]++;
        }
    };
    auto removeLeft = [&](int x) {
        freqB[comp[x]]--;
        if (goodEnd[x]) {
            freqGood[comp[x]]--;
        }
        curAns -= countLeft(x);
    };
    auto removeRight = [&](int x) {
        freqB[comp[x]]--;
        if (goodEnd[x]) {
            freqGood[comp[x]]--;
        }
        curAns -= countRight(x);
    };
    for (int i = 0; i < Q; i++) {
        int L = qs[i].l;
        int Rr = qs[i].r;
        while (curL > L) {
            curL--;
            addLeft(curL);
        }
        while (curR < Rr) {
            curR++;
            addRight(curR);
        }
        while (curL < L) {
            removeLeft(curL);
            curL++;
        }
        while (curR > Rr) {
            removeRight(curR);
            curR--;
        }
        ans[qs[i].idx] = curAns;
    }
    return ans;}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int p = stoi(first_multiple_input[0]);

    int q = stoi(first_multiple_input[1]);

    string s;
    getline(cin, s);

    vector<vector<int>> queries(q);

    for (int i = 0; i < q; i++) {
        queries[i].resize(2);

        string queries_row_temp_temp;
        getline(cin, queries_row_temp_temp);

        vector<string> queries_row_temp = split(rtrim(queries_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int queries_row_item = stoi(queries_row_temp[j]);

            queries[i][j] = queries_row_item;
        }
    }

    vector<long long> result = solve(p, s, queries);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << "\n";
        }
    }    fout << "\n";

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
