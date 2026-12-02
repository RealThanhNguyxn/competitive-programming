#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'hardDrive' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. 2D_INTEGER_ARRAY hdds
 */

long long hardDrive(int k, vector<vector<int>> hdds) {
    int n = (int)hdds.size();
    struct PairInfo {
        long long l;
        long long r;
        long long s;
    };
    vector<PairInfo> pairs(n);
    vector<long long> allVals;
    allVals.reserve(2 * n);
    for (int i = 0; i < n; i++) {
        long long a = hdds[i][0];
        long long b = hdds[i][1];
        pairs[i].l = min(a, b);
        pairs[i].r = max(a, b);
        pairs[i].s = a + b;
        allVals.push_back(a);
        allVals.push_back(b);
    }
    sort(pairs.begin(), pairs.end(), [](const PairInfo &x, const PairInfo &y) {
        return x.s < y.s;
    });
    sort(allVals.begin(), allVals.end());
    allVals.erase(unique(allVals.begin(), allVals.end()), allVals.end());
    int M = (int)allVals.size();
    struct PSTNode {
        int left;
        int right;
        int cnt;
        long long sum;
    };
    vector<PSTNode> seg;
    seg.reserve(4000000);
    seg.push_back({0, 0, 0, 0});
    function<int(int, int, int, int, long long)> update = [&](int prev, int tl, int tr, int pos, long long val) -> int {
        int cur = (int)seg.size();
        seg.push_back(seg[prev]);
        seg[cur].cnt += 1;
        seg[cur].sum += val;
        if (tl != tr) {
            int tm = (tl + tr) / 2;
            if (pos <= tm) {
                seg[cur].left = update(seg[prev].left, tl, tm, pos, val);
            } else {
                seg[cur].right = update(seg[prev].right, tm + 1, tr, pos, val);
            }
        }
        return cur;
    };
    vector<int> roots(n + 1, 0);
    roots[0] = 0;
    for (int i = 1; i <= n; i++) {
        int p1 = (int)(lower_bound(allVals.begin(), allVals.end(), pairs[i - 1].l) - allVals.begin());
        int p2 = (int)(lower_bound(allVals.begin(), allVals.end(), pairs[i - 1].r) - allVals.begin());
        int root = update(roots[i - 1], 0, M - 1, p1, pairs[i - 1].l);
        root = update(root, 0, M - 1, p2, pairs[i - 1].r);
        roots[i] = root;
    }
    auto groupCost = [&](int L, int R) -> long long {
        int u = roots[R];
        int v = roots[L - 1];
        long long totalCnt = seg[u].cnt - seg[v].cnt;
        long long totalSum = seg[u].sum - seg[v].sum;
        long long kth = (totalCnt + 1) / 2;
        int tl = 0;
        int tr = M - 1;
        long long cntLeft = 0;
        long long sumLeft = 0;
        int uu = u;
        int vv = v;
        while (tl != tr) {
            int tm = (tl + tr) / 2;
            int leftU = seg[uu].left;
            int leftV = seg[vv].left;
            long long cntL = (long long)seg[leftU].cnt - seg[leftV].cnt;
            if (kth <= cntL) {
                uu = leftU;
                vv = leftV;
                tr = tm;
            } else {
                kth -= cntL;
                cntLeft += cntL;
                sumLeft += seg[leftU].sum - seg[leftV].sum;
                uu = seg[uu].right;
                vv = seg[vv].right;
                tl = tm + 1;
            }
        }
        long long medianVal = allVals[tl];
        long long cntLeaf = (long long)seg[uu].cnt - seg[vv].cnt;
        long long sumLeaf = seg[uu].sum - seg[vv].sum;
        cntLeft += cntLeaf;
        sumLeft += sumLeaf;
        long long cntRight = totalCnt - cntLeft;
        long long sumRight = totalSum - sumLeft;
        long long cost = medianVal * cntLeft - sumLeft + sumRight - medianVal * cntRight;
        return cost;
    };
    const long long INF = (long long)4e18;
    vector<long long> dpPrev(n + 1, INF);
    vector<long long> dpCurr(n + 1, INF);
    dpPrev[0] = 0;
    for (int i = 1; i <= n; i++) {
        dpPrev[i] = groupCost(1, i);
    }
    if (k == 1) {
        return dpPrev[n];
    }
    function<void(int, int, int, int)> solveDC = [&](int l, int r, int optL, int optR) {
        if (l > r) {
            return;
        }
        int mid = (l + r) / 2;
        long long best = INF;
        int bestOpt = -1;
        int start = optL;
        int end = min(mid - 1, optR);
        for (int j = start; j <= end; j++) {
            if (dpPrev[j] == INF) {
                continue;
            }
            long long val = dpPrev[j] + groupCost(j + 1, mid);
            if (val < best) {
                best = val;
                bestOpt = j;
            }
        }
        dpCurr[mid] = best;
        solveDC(l, mid - 1, optL, bestOpt == -1 ? optR : bestOpt);
        solveDC(mid + 1, r, bestOpt == -1 ? optL : bestOpt, optR);
    };
    for (int t = 2; t <= k; t++) {
        fill(dpCurr.begin(), dpCurr.end(), INF);
        solveDC(t, n, t - 1, n - 1);
        dpPrev.swap(dpCurr);
    }
    return dpPrev[n];
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    vector<vector<int>> hdds(n);

    for (int i = 0; i < n; i++) {
        hdds[i].resize(2);

        string hdds_row_temp_temp;
        getline(cin, hdds_row_temp_temp);

        vector<string> hdds_row_temp = split(rtrim(hdds_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int hdds_row_item = stoi(hdds_row_temp[j]);

            hdds[i][j] = hdds_row_item;
        }
    }

    long long result = hardDrive(k, hdds);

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
