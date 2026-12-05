#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY arr as parameter.
 */

int solve(vector<int> arr) {
    const long long MOD = 1000000007LL;
    const long long INV2 = 500000004LL;
    int n = (int)arr.size();
    vector<pair<int, int>> vp;
    vp.reserve(n);
    for (int i = 0; i < n; ++i) {
        vp.push_back(make_pair(arr[i], i));
    }
    sort(vp.begin(), vp.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        return a.first > b.first;
    });
    struct DSU {
        vector<int> p;
        vector<int> len;
        DSU(int n) : p(n, -1), len(n, 0) {
        }
        int find(int x) {
            while (p[x] != x) {
                p[x] = p[p[x]];
                x = p[x];
            }
            return x;
        }
    };
    DSU dsu(n);
    vector<int> active(n, 0);
    long long totalSubMod = 0;
    long long sumSubSqMod = 0;
    long long sumWithinMod = 0;
    auto addRun = [&](long long L, long long sign) {
        long long sub = (long long)((__int128)L * (L + 1) / 2 % MOD);
        __int128 prod = (__int128)(L + 2) * (L + 1) * L * (L - 1);
        prod /= 24;
        long long within = (long long)(prod % MOD);
        if (sign > 0) {
            totalSubMod = (totalSubMod + sub) % MOD;
            sumSubSqMod = (sumSubSqMod + sub * sub) % MOD;
            sumWithinMod = (sumWithinMod + within) % MOD;
        } else {
            totalSubMod = (totalSubMod - sub + MOD) % MOD;
            sumSubSqMod = (sumSubSqMod - sub * sub % MOD + MOD) % MOD;
            sumWithinMod = (sumWithinMod - within + MOD) % MOD;
        }
    };
    auto mergeRuns = [&](int x, int y) {
        int rx = dsu.find(x);
        int ry = dsu.find(y);
        if (rx == ry) {
            return;
        }
        addRun(dsu.len[rx], -1);
        addRun(dsu.len[ry], -1);
        int newLen = dsu.len[rx] + dsu.len[ry];
        dsu.p[ry] = rx;
        dsu.len[rx] = newLen;
        addRun(newLen, 1);
    };
    auto activate = [&](int pos) {
        active[pos] = 1;
        dsu.p[pos] = pos;
        dsu.len[pos] = 1;
        addRun(1, 1);
        if (pos > 0 && active[pos - 1]) {
            mergeRuns(pos, pos - 1);
        }
        if (pos + 1 < n && active[pos + 1]) {
            mergeRuns(pos, pos + 1);
        }
    };
    long long ans = 0;
    size_t idx = 0;
    while (idx < vp.size()) {
        size_t j = idx;
        while (j < vp.size() && vp[j].first == vp[idx].first) {
            ++j;
        }
        for (size_t k = idx; k < j; ++k) {
            activate(vp[k].second);
        }
        long long v = vp[idx].first;
        long long nextV = 0;
        if (j < vp.size()) {
            nextV = vp[j].first;
        }
        long long gap = v - nextV;
        long long cross = totalSubMod * totalSubMod % MOD;
        cross = (cross - sumSubSqMod + MOD) % MOD;
        cross = cross * INV2 % MOD;
        long long Pmod = (sumWithinMod + cross) % MOD;
        ans = (ans + Pmod * (gap % MOD)) % MOD;
        idx = j;
    }
    return (int)ans;
}

int main(){
    ofstream fout(getenv("OUTPUT_PATH"));

    string arr_count_temp;
    getline(cin, arr_count_temp);

    int arr_count = stoi(ltrim(rtrim(arr_count_temp)));

    string arr_temp_temp;
    getline(cin, arr_temp_temp);

    vector<string> arr_temp = split(rtrim(arr_temp_temp));

    vector<int> arr(arr_count);

    for (int i = 0; i < arr_count; i++) {
        int arr_item = stoi(arr_temp[i]);

        arr[i] = arr_item;
    }

    int result = solve(arr);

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
