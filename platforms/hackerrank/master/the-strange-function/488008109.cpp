#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'maximumValue' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts INTEGER_ARRAY a as parameter.
 */

long maximumValue(vector<int> a) {
    // Return the maximum value of f among all subsegments .
    int n = a.size();
    if (n == 0) {
        return 0;
    }
    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; i++) {
        pref[i + 1] = pref[i] + a[i];
    }
    const long long NEG = (long long)-4e18;
    vector<long long> segMax(4 * n, NEG);
    vector<long long> segLazy(4 * n, 0);
    function<void(int)> segPush = [&](int node) {
        if (segLazy[node] != 0) {
            for (int child = node * 2; child <= node * 2 + 1; child++) {
                segMax[child] += segLazy[node];
                segLazy[child] += segLazy[node];
            }
            segLazy[node] = 0;
        }
    };
    function<void(int, int, int, int, long long)> pointSet;
    pointSet = [&](int node, int l, int r, int idx, long long val) {
        if (l == r) {
            segMax[node] = val;
            segLazy[node] = 0;
            return;
        }
        segPush(node);
        int mid = (l + r) / 2;
        if (idx <= mid) {
            pointSet(node * 2, l, mid, idx, val);
        } else {
            pointSet(node * 2 + 1, mid + 1, r, idx, val);
        }
        segMax[node] = max(segMax[node * 2], segMax[node * 2 + 1]);
    };
    function<void(int, int, int, int, int, long long)> rangeAdd;
    rangeAdd = [&](int node, int l, int r, int ql, int qr, long long val) {
        if (qr < l || r < ql) {
            return;
        }
        if (ql <= l && r <= qr) {
            segMax[node] += val;
            segLazy[node] += val;
            return;
        }
        segPush(node);
        int mid = (l + r) / 2;
        rangeAdd(node * 2, l, mid, ql, qr, val);
        rangeAdd(node * 2 + 1, mid + 1, r, ql, qr, val);
        segMax[node] = max(segMax[node * 2], segMax[node * 2 + 1]);
    };
    function<long long(int, int, int, int, int)> rangeQuery;
    rangeQuery = [&](int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) {
            return NEG;
        }
        if (ql <= l && r <= qr) {
            return segMax[node];
        }
        segPush(node);
        int mid = (l + r) / 2;
        return max(rangeQuery(node * 2, l, mid, ql, qr), rangeQuery(node * 2 + 1, mid + 1, r, ql, qr));
    };
    struct MaxSeg {
        int val;
        int l;
        int r;
    };
    struct GcdSeg {
        int g;
        int l;
        int r;
    };
    vector<MaxSeg> maxSt;
    vector<GcdSeg> prevG;
    vector<GcdSeg> curG;
    long long ans = 0;
    for (int r = 0; r < n; r++) {
        pointSet(1, 0, n - 1, r, -pref[r] - a[r]);
        int curL = r;
        while (!maxSt.empty() && maxSt.back().val <= a[r]) {
            rangeAdd(1, 0, n - 1, maxSt.back().l, maxSt.back().r, -(long long)(a[r] - maxSt.back().val));
            curL = maxSt.back().l;
            maxSt.pop_back();
        }
        MaxSeg ns;
        ns.val = a[r];
        ns.l = curL;
        ns.r = r;
        maxSt.push_back(ns);
        curG.clear();
        GcdSeg first;
        first.g = abs(a[r]);
        first.l = r;
        first.r = r;
        curG.push_back(first);
        for (int i = 0; i < (int)prevG.size(); i++) {
            int ng = __gcd(prevG[i].g, abs(a[r]));
            if (ng == curG.back().g) {
                curG.back().l = prevG[i].l;
            } else {
                GcdSeg gs;
                gs.g = ng;
                gs.l = prevG[i].l;
                gs.r = prevG[i].r;
                curG.push_back(gs);
            }
        }
        for (int i = 0; i < (int)curG.size(); i++) {
            if (curG[i].g == 0) {
                continue;
            }
            long long best = rangeQuery(1, 0, n - 1, curG[i].l, curG[i].r);
            long long sumMinusMax = pref[r + 1] + best;
            long long cand = (long long)curG[i].g * sumMinusMax;
            ans = max(ans, cand);
        }
        prevG = curG;
    }
    return (long)ans;
}int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string a_temp_temp;
    getline(cin, a_temp_temp);

    vector<string> a_temp = split(rtrim(a_temp_temp));

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        int a_item = stoi(a_temp[i]);

        a[i] = a_item;
    }

    long result = maximumValue(a);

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
