#include <bits/stdc++.h>

using namespace std;

vector<string> split_string(string);

// Complete the solve function below.
vector<long long> solve(vector<long> a, vector<vector<long>> queries) {
    int n = (int)a.size();
    int q = (int)queries.size();
    vector<int> A(n);
    for (int i = 0; i < n; i++) {
        A[i] = (int)a[i];
    }
    vector<long long> ans(q);
    if (n == 0 || q == 0) {
        return ans;
    }
    struct SegInfo {
        int lo;
        int hi;
        int v;
    };
    vector<SegInfo> segsRflat;
    segsRflat.reserve((size_t)n * 8);
    vector<int> segRstart(n);
    vector<int> segRcount(n);
    vector<SegInfo> prev;
    vector<SegInfo> cur;
    prev.reserve(20);
    cur.reserve(20);
    for (int r = 0; r < n; r++) {
        segRstart[r] = (int)segsRflat.size();
        cur.clear();
        cur.push_back({r, r, A[r]});
        for (int i = 0; i < (int)prev.size(); i++) {
            int nv = prev[i].v & A[r];
            if (nv == cur.back().v) {
                cur.back().lo = prev[i].lo;
            } else {
                cur.push_back({prev[i].lo, prev[i].hi, nv});
            }
        }
        segRcount[r] = (int)cur.size();
        for (int i = 0; i < (int)cur.size(); i++) {
            segsRflat.push_back(cur[i]);
        }
        prev = cur;
    }
    vector<SegInfo> segsLflat;
    segsLflat.reserve((size_t)n * 8);
    vector<int> segLstart(n);
    vector<int> segLcount(n);
    prev.clear();
    for (int l = n - 1; l >= 0; l--) {
        segLstart[l] = (int)segsLflat.size();
        cur.clear();
        cur.push_back({l, l, A[l]});
        for (int i = 0; i < (int)prev.size(); i++) {
            int nv = prev[i].v & A[l];
            if (nv == cur.back().v) {
                cur.back().hi = prev[i].hi;
            } else {
                cur.push_back({prev[i].lo, prev[i].hi, nv});
            }
        }
        segLcount[l] = (int)cur.size();
        for (int i = 0; i < (int)cur.size(); i++) {
            segsLflat.push_back(cur[i]);
        }
        prev = cur;
    }
    struct Query {
        int l;
        int r;
        int x;
        int idx;
        long long ord;
    };
    struct Hilbert {
        static long long calc(int x, int y, int pow = 21, int rot = 0) {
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
    vector<Query> qs(q);
    for (int i = 0; i < q; i++) {
        int L = (int)queries[i][0] - 1;
        int R = (int)queries[i][1] - 1;
        int X = (int)queries[i][2];
        if (L < 0) {
            L = 0;
        }
        if (R >= n) {
            R = n - 1;
        }
        qs[i].l = L;
        qs[i].r = R;
        qs[i].x = X;
        qs[i].idx = i;
        qs[i].ord = Hilbert::calc(L, R);
    }
    sort(qs.begin(), qs.end(), [](const Query &u, const Query &v) {
        return u.ord < v.ord;
    });
    const int VMAX = 1 << 18;
    vector<long long> freq(VMAX, 0);
    vector<long long> blockSum(512, 0);
    auto freqAdd = [&](int v, int delta) {
        freq[v] += delta;
        blockSum[v >> 9] += delta;
    };
    int curL = 0;
    int curR = -1;
    auto addRight = [&](int r) {
        int start = segRstart[r];
        int cntSeg = segRcount[r];
        for (int i = 0; i < cntSeg; i++) {
            SegInfo seg = segsRflat[start + i];
            int lo = seg.lo > curL ? seg.lo : curL;
            if (lo > seg.hi) {
                continue;
            }
            int cnt = seg.hi - lo + 1;
            freqAdd(seg.v, cnt);
        }
    };
    auto removeRight = [&](int r) {
        int start = segRstart[r];
        int cntSeg = segRcount[r];
        for (int i = 0; i < cntSeg; i++) {
            SegInfo seg = segsRflat[start + i];
            int lo = seg.lo > curL ? seg.lo : curL;
            if (lo > seg.hi) {
                continue;
            }
            int cnt = seg.hi - lo + 1;
            freqAdd(seg.v, -cnt);
        }
    };
    auto addLeft = [&](int l) {
        int start = segLstart[l];
        int cntSeg = segLcount[l];
        for (int i = 0; i < cntSeg; i++) {
            SegInfo seg = segsLflat[start + i];
            int hi = seg.hi < curR ? seg.hi : curR;
            if (seg.lo > hi) {
                continue;
            }
            int cnt = hi - seg.lo + 1;
            freqAdd(seg.v, cnt);
        }
    };
    auto removeLeft = [&](int l) {
        int start = segLstart[l];
        int cntSeg = segLcount[l];
        for (int i = 0; i < cntSeg; i++) {
            SegInfo seg = segsLflat[start + i];
            int hi = seg.hi < curR ? seg.hi : curR;
            if (seg.lo > hi) {
                continue;
            }
            int cnt = hi - seg.lo + 1;
            freqAdd(seg.v, -cnt);
        }
    };
    auto prefixSum = [&](int X) -> long long {
        if (X >= VMAX - 1) {
            long long len = (long long)curR - curL + 1;
            return len * (len + 1) / 2;
        }
        if (X < 0) {
            return 0;
        }
        long long res = 0;
        int block = X >> 9;
        for (int b = 0; b < block; b++) {
            res += blockSum[b];
        }
        int startV = block << 9;
        for (int v = startV; v <= X; v++) {
            res += freq[v];
        }
        return res;
    };
    for (int i = 0; i < q; i++) {
        int L = qs[i].l;
        int R = qs[i].r;
        while (curL > L) {
            curL--;
            addLeft(curL);
        }
        while (curR < R) {
            curR++;
            addRight(curR);
        }
        while (curL < L) {
            removeLeft(curL);
            curL++;
        }
        while (curR > R) {
            removeRight(curR);
            curR--;
        }
        long long res = prefixSum(qs[i].x);
        ans[qs[i].idx] = res;
    }
    return ans;}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string nq_temp;
    getline(cin, nq_temp);

    vector<string> nq = split_string(nq_temp);

    int n = stoi(nq[0]);

    int q = stoi(nq[1]);

    string a_temp_temp;
    vector<long> a(n);

    for (int a_itr = 0; a_itr < n; a_itr++) {
        cin >> a[a_itr];    }

    vector<vector<long>> queries(q);
    for (int queries_row_itr = 0; queries_row_itr < q; queries_row_itr++) {
        queries[queries_row_itr].resize(3);

        for (int queries_column_itr = 0; queries_column_itr < 3; queries_column_itr++) {
            cin >> queries[queries_row_itr][queries_column_itr];
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    vector<long long> result = solve(a, queries);

    for (int result_itr = 0; result_itr < result.size(); result_itr++) {
        fout << result[result_itr];

        if (result_itr != result.size() - 1) {
            fout << "\n";        }
    }

    fout << "\n";

    fout.close();

    return 0;
}

vector<string> split_string(string input_string) {
    string::iterator new_end = unique(input_string.begin(), input_string.end(), [] (const char &x, const char &y) {
        return x == y and x == ' ';
    });

    input_string.erase(new_end, input_string.end());

    while (input_string[input_string.length() - 1] == ' ') {
        input_string.pop_back();
    }

    vector<string> splits;
    char delimiter = ' ';

    size_t i = 0;
    size_t pos = input_string.find(delimiter);

    while (pos != string::npos) {
        splits.push_back(input_string.substr(i, pos - i));

        i = pos + 1;
        pos = input_string.find(delimiter, i);
    }

    splits.push_back(input_string.substr(i, min(pos, input_string.length()) - i + 1));

    return splits;
}
