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
   *  1. STRING s
   *  2. INTEGER_ARRAY queries
   */
  
  vector<int> solve(string s, vector<long long> queries) {
    int n = (int)s.size();
    vector<int> ans;
    ans.reserve(queries.size());
    if (n == 0) {
        for (int i = 0; i < (int)queries.size(); i++) {
            ans.push_back(-1);
        }
        return ans;
    }
    const long long MOD = 1000000007LL;
    const long long A = 100001LL;
    vector<long long> powA(n + 1);
    powA[0] = 1;
    for (int i = 1; i <= n; i++) {
        powA[i] = powA[i - 1] * A % MOD;
    }
    vector<array<int, 26>> next;
    vector<int> link;
    vector<int> len;
    vector<long long> occ;
    vector<long long> hashv;
    vector<int> firstPos;
    auto newNode = [&](int length) -> int {
        array<int, 26> arr;
        arr.fill(-1);
        next.push_back(arr);
        len.push_back(length);
        link.push_back(0);
        occ.push_back(0);
        hashv.push_back(0);
        firstPos.push_back(0);
        return (int)next.size() - 1;
    };
    newNode(-1);
    newNode(0);
    link[0] = 0;
    link[1] = 0;
    int last = 1;
    for (int i = 0; i < n; i++) {
        int ch = s[i] - 'a';
        int cur = last;
        while (true) {
            int curLen = len[cur];
            if (i - 1 - curLen >= 0 && s[i - 1 - curLen] == s[i]) {
                break;
            }
            cur = link[cur];
        }
        if (next[cur][ch] != -1) {
            last = next[cur][ch];
            occ[last]++;
            continue;
        }
        int newIdx = newNode(len[cur] + 2);
        long long chVal = (long long)(unsigned char)s[i];
        if (len[cur] == -1) {
            hashv[newIdx] = chVal;
        } else {
            hashv[newIdx] = (chVal * powA[len[cur] + 1] + A * hashv[cur] + chVal) % MOD;
        }
        firstPos[newIdx] = i - len[newIdx] + 1;
        occ[newIdx] = 1;
        if (len[newIdx] == 1) {
            link[newIdx] = 1;
        } else {
            int linkCand = link[cur];
            while (true) {
                int candLen = len[linkCand];
                if (i - 1 - candLen >= 0 && s[i - 1 - candLen] == s[i]) {
                    break;
                }
                linkCand = link[linkCand];
            }
            link[newIdx] = next[linkCand][ch];
        }
        next[cur][ch] = newIdx;
        last = newIdx;
    }
    int nodeCnt = (int)next.size();
    vector<int> orderNodes;
    for (int i = 2; i < nodeCnt; i++) {
        orderNodes.push_back(i);
    }
    sort(orderNodes.begin(), orderNodes.end(), [&](int a, int b) {
        return len[a] > len[b];
    });
    for (int i = 0; i < (int)orderNodes.size(); i++) {
        int idx = orderNodes[i];
        occ[link[idx]] += occ[idx];
    }
    struct Pal {
        int start;
        int len;
        long long hash;
        long long occ;
    };
    vector<Pal> pals;
    for (int i = 2; i < nodeCnt; i++) {
        Pal p;
        p.start = firstPos[i];
        p.len = len[i];
        p.hash = hashv[i];
        p.occ = occ[i];
        pals.push_back(p);
    }
    vector<int> sa(n);
    vector<int> rnk(n);
    vector<int> tmp(n);
    for (int i = 0; i < n; i++) {
        sa[i] = i;
        rnk[i] = (unsigned char)s[i];
    }
    for (int k = 1; k < n; k <<= 1) {
        auto cmp = [&](int i, int j) -> bool {
            if (rnk[i] != rnk[j]) {
                return rnk[i] < rnk[j];
            }
            int ri = (i + k < n) ? rnk[i + k] : -1;
            int rj = (j + k < n) ? rnk[j + k] : -1;
            return ri < rj;
        };
        sort(sa.begin(), sa.end(), cmp);
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; i++) {
            tmp[sa[i]] = tmp[sa[i - 1]] + (cmp(sa[i - 1], sa[i]) ? 1 : 0);
        }
        rnk = tmp;
        if (rnk[sa[n - 1]] == n - 1) {
            break;
        }
    }
    vector<int> rankPos(n);
    for (int i = 0; i < n; i++) {
        rankPos[sa[i]] = i;
    }
    vector<int> lcp(n, 0);
    int h = 0;
    for (int i = 0; i < n; i++) {
        int r = rankPos[i];
        if (r == 0) {
            continue;
        }
        int j = sa[r - 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) {
            h++;
        }
        lcp[r] = h;
        if (h > 0) {
            h--;
        }
    }
    vector<int> lg(n + 1);
    lg[1] = 0;
    for (int i = 2; i <= n; i++) {
        lg[i] = lg[i / 2] + 1;
    }
    int LOGV = lg[n] + 1;
    vector<vector<int>> stL(LOGV, vector<int>(n));
    for (int i = 0; i < n; i++) {
        stL[0][i] = lcp[i];
    }
    for (int k = 1; k < LOGV; k++) {
        for (int i = 0; i + (1 << k) <= n; i++) {
            stL[k][i] = min(stL[k - 1][i], stL[k - 1][i + (1 << (k - 1))]);
        }
    }
    auto getLCP = [&](int p1, int p2) -> int {
        if (p1 == p2) {
            return n - p1;
        }
        int r1 = rankPos[p1];
        int r2 = rankPos[p2];
        if (r1 > r2) {
            swap(r1, r2);
        }
        int l = r1 + 1;
        int r = r2;
        int k = lg[r - l + 1];
        return min(stL[k][l], stL[k][r - (1 << k) + 1]);
    };
    sort(pals.begin(), pals.end(), [&](const Pal &A_, const Pal &B_) -> bool {
        if (A_.start == B_.start) {
            return A_.len < B_.len;
        }
        int common = getLCP(A_.start, B_.start);
        int minLen = min(A_.len, B_.len);
        if (common >= minLen) {
            return A_.len < B_.len;
        }
        return s[A_.start + common] < s[B_.start + common];
    });
    vector<long long> pref(pals.size());
    long long running = 0;
    for (int i = 0; i < (int)pals.size(); i++) {
        running += pals[i].occ;
        pref[i] = running;
    }
    long long totalOcc = running;
    for (int i = 0; i < (int)queries.size(); i++) {
        long long k = queries[i];
        if (k < 1 || k > totalOcc) {
            ans.push_back(-1);
        } else {
            int idx = (int)(lower_bound(pref.begin(), pref.end(), k) - pref.begin());
            ans.push_back((int)pals[idx].hash);
        }
    }
    return ans;
}
int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int q = stoi(first_multiple_input[1]);

    string s;
    getline(cin, s);

    vector<long long> queries(q);

    for (int i = 0; i < q; i++) {
        string queries_item_temp;
        getline(cin, queries_item_temp);

        long long queries_item = stoll(ltrim(rtrim(queries_item_temp)));
        queries[i] = queries_item;
    }

    vector<int> result = solve(s, queries);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << "\n";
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
