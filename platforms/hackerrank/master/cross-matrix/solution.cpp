#include <bits/stdc++.h>
using namespace std;

using i128 = __int128_t;

static long long T2(long long k) { return k * (k + 1) / 2; }
static long long U3(long long k) { return k * (k + 1) * (k + 2) / 6; }
static long long S2(long long k) { return k * (k + 1) * (2 * k + 1) / 6; } // sum of squares 0..k

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;
    vector<string> g(N);
    for (int i = 0; i < N; i++) cin >> g[i];

    vector<vector<short>> upH(N, vector<short>(N, 0)), downH(N, vector<short>(N, 0));
    vector<vector<short>> rightRun(N, vector<short>(N, 0)), leftRun(N, vector<short>(N, 0));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            if (g[i][j] == '1') {
                upH[i][j] = (i ? upH[i - 1][j] : 0) + 1;
                leftRun[i][j] = (j ? leftRun[i][j - 1] : 0) + 1;
            }
        }
    for (int i = N - 1; i >= 0; i--)
        for (int j = N - 1; j >= 0; j--) {
            if (g[i][j] == '1') {
                downH[i][j] = (i + 1 < N ? downH[i + 1][j] : 0) + 1;
                rightRun[i][j] = (j + 1 < N ? rightRun[i][j + 1] : 0) + 1;
            }
        }

    // Sum of subarray minimums of an array (heights), O(N) with a stack.
    auto subarrayMinSum = [&](const vector<short>& h) -> long long {
        long long total = 0, cur = 0;
        vector<pair<int, int>> st; // (height, count)
        for (int r = 0; r < N; r++) {
            int cnt = 1;
            while (!st.empty() && st.back().first >= h[r]) {
                cur -= (long long)st.back().first * st.back().second;
                cnt += st.back().second;
                st.pop_back();
            }
            st.emplace_back(h[r], cnt);
            cur += (long long)h[r] * cnt;
            total += cur;
        }
        return total;
    };

    vector<long long> cntB(N), cntT(N), cntR(N), cntL(N);
    vector<short> col(N);
    for (int b = 0; b < N; b++) cntB[b] = subarrayMinSum(upH[b]);
    for (int t = 0; t < N; t++) cntT[t] = subarrayMinSum(downH[t]);
    for (int r = 0; r < N; r++) {
        for (int i = 0; i < N; i++) col[i] = leftRun[i][r];
        cntR[r] = subarrayMinSum(col);
    }
    for (int l = 0; l < N; l++) {
        for (int i = 0; i < N; i++) col[i] = rightRun[i][l];
        cntL[l] = subarrayMinSum(col);
    }

    long long Rtot = 0;
    for (auto v : cntB) Rtot += v;

    // C = sum over all-1 rectangles B of T(height) * T(width).
    i128 C = 0;
    {
        struct Seg { int H; int l1; };
        vector<Seg> st;
        st.reserve(N);
        for (int b = 0; b < N; b++) {
            st.clear();
            i128 A0 = 0, A1 = 0, A2 = 0;
            auto segAgg = [&](int l1, int l2, long long& cnt, long long& sumL, long long& sumL2) {
                cnt = (long long)l2 - l1 + 1;
                sumL = (long long)(l1 + l2) * cnt / 2;
                sumL2 = S2(l2) - (l1 ? S2(l1 - 1) : 0);
            };
            for (int r = 0; r < N; r++) {
                int h = upH[b][r];
                int l1 = r;
                while (!st.empty() && st.back().H >= h) {
                    long long cnt, sumL, sumL2;
                    segAgg(st.back().l1, l1 - 1, cnt, sumL, sumL2);
                    long long u = U3(st.back().H);
                    A0 -= (i128)u * cnt;
                    A1 -= (i128)u * sumL;
                    A2 -= (i128)u * sumL2;
                    l1 = st.back().l1;
                    st.pop_back();
                }
                {
                    long long cnt, sumL, sumL2;
                    segAgg(l1, r, cnt, sumL, sumL2);
                    long long u = U3(h);
                    A0 += (i128)u * cnt;
                    A1 += (i128)u * sumL;
                    A2 += (i128)u * sumL2;
                }
                st.push_back({h, l1});
                i128 add = ((i128)(r + 1) * (r + 2) * A0 - (i128)(2 * r + 3) * A1 + A2) / 2;
                C += add;
            }
        }
    }

    // Per-row prefix/suffix rectangle counts for the P arrays.
    // rowRightCum[h][j]: rects with this row as bottom (using upH) and right <= j.
    // rowLeftCum[h][j]: rects with this row as bottom and left >= j.
    auto rowRightCum = [&](const vector<short>& h, vector<long long>& out) {
        long long cur = 0, run = 0;
        vector<pair<int, int>> st;
        for (int r = 0; r < N; r++) {
            int cnt = 1;
            while (!st.empty() && st.back().first >= h[r]) {
                cur -= (long long)st.back().first * st.back().second;
                cnt += st.back().second;
                st.pop_back();
            }
            st.emplace_back(h[r], cnt);
            cur += (long long)h[r] * cnt;
            run += cur;
            out[r] = run;
        }
    };
    auto rowLeftCum = [&](const vector<short>& h, vector<long long>& out) {
        long long cur = 0, run = 0;
        vector<pair<int, int>> st;
        for (int l = N - 1; l >= 0; l--) {
            int cnt = 1;
            while (!st.empty() && st.back().first >= h[l]) {
                cur -= (long long)st.back().first * st.back().second;
                cnt += st.back().second;
                st.pop_back();
            }
            st.emplace_back(h[l], cnt);
            cur += (long long)h[l] * cnt;
            run += cur;
            out[l] = run;
        }
    };

    vector<vector<long long>> P(N, vector<long long>(N, 0)), P2(N, vector<long long>(N, 0));
    vector<vector<long long>> P3(N, vector<long long>(N, 0)), P4(N, vector<long long>(N, 0));
    vector<long long> rowCum(N);
    for (int b = 0; b < N; b++) {
        rowRightCum(upH[b], rowCum);
        for (int j = 0; j < N; j++) P[b][j] = rowCum[j] + (b ? P[b - 1][j] : 0);
        rowLeftCum(upH[b], rowCum);
        for (int j = 0; j < N; j++) P2[b][j] = rowCum[j] + (b ? P2[b - 1][j] : 0);
    }
    for (int t = N - 1; t >= 0; t--) {
        rowRightCum(downH[t], rowCum);
        for (int j = 0; j < N; j++) P3[t][j] = rowCum[j] + (t + 1 < N ? P3[t + 1][j] : 0);
        rowLeftCum(downH[t], rowCum);
        for (int j = 0; j < N; j++) P4[t][j] = rowCum[j] + (t + 1 < N ? P4[t + 1][j] : 0);
    }

    // cntTL[t][l] = sum_{b>=t} min(rightRun[t..b][l]); cntBL[b][l] = sum_{t<=b} min(rightRun[t..b][l]).
    vector<vector<int>> cntTL(N, vector<int>(N, 0)), cntTR(N, vector<int>(N, 0));
    vector<vector<int>> cntBL(N, vector<int>(N, 0)), cntBR(N, vector<int>(N, 0));
    vector<pair<int, int>> st;
    for (int l = 0; l < N; l++) {
        st.clear();
        long long cur = 0;
        for (int t = N - 1; t >= 0; t--) {
            int h = rightRun[t][l];
            int cnt = 1;
            while (!st.empty() && st.back().first >= h) {
                cur -= (long long)st.back().first * st.back().second;
                cnt += st.back().second;
                st.pop_back();
            }
            st.emplace_back(h, cnt);
            cur += (long long)h * cnt;
            cntTL[t][l] = (int)cur;
        }
        st.clear();
        cur = 0;
        for (int b = 0; b < N; b++) {
            int h = rightRun[b][l];
            int cnt = 1;
            while (!st.empty() && st.back().first >= h) {
                cur -= (long long)st.back().first * st.back().second;
                cnt += st.back().second;
                st.pop_back();
            }
            st.emplace_back(h, cnt);
            cur += (long long)h * cnt;
            cntBL[b][l] = (int)cur;
        }
    }
    for (int r = 0; r < N; r++) {
        st.clear();
        long long cur = 0;
        for (int t = N - 1; t >= 0; t--) {
            int h = leftRun[t][r];
            int cnt = 1;
            while (!st.empty() && st.back().first >= h) {
                cur -= (long long)st.back().first * st.back().second;
                cnt += st.back().second;
                st.pop_back();
            }
            st.emplace_back(h, cnt);
            cur += (long long)h * cnt;
            cntTR[t][r] = (int)cur;
        }
        st.clear();
        cur = 0;
        for (int b = 0; b < N; b++) {
            int h = leftRun[b][r];
            int cnt = 1;
            while (!st.empty() && st.back().first >= h) {
                cur -= (long long)st.back().first * st.back().second;
                cnt += st.back().second;
                st.pop_back();
            }
            st.emplace_back(h, cnt);
            cur += (long long)h * cnt;
            cntBR[b][r] = (int)cur;
        }
    }

    i128 both = 0;
    for (int t = 0; t < N; t++)
        for (int l = 0; l < N; l++) {
            if (t > 0 && l > 0) both += (i128)P[t - 1][l - 1] * cntTL[t][l];
            if (t > 0 && l < N - 1) both += (i128)P2[t - 1][l + 1] * cntTR[t][l];
        }
    for (int b = 0; b < N; b++)
        for (int l = 0; l < N; l++) {
            if (b < N - 1 && l > 0) both += (i128)P3[b + 1][l - 1] * cntBL[b][l];
            if (b < N - 1 && l < N - 1) both += (i128)P4[b + 1][l + 1] * cntBR[b][l];
        }

    vector<long long> suffTop(N + 1, 0), suffLeft(N + 1, 0);
    for (int t = N - 1; t >= 0; t--) suffTop[t] = suffTop[t + 1] + cntT[t];
    for (int l = N - 1; l >= 0; l--) suffLeft[l] = suffLeft[l + 1] + cntL[l];

    i128 rowDis = 0, colDis = 0;
    for (int b = 0; b < N; b++) rowDis += (i128)cntB[b] * suffTop[b + 1];
    rowDis *= 2;
    for (int r = 0; r < N; r++) colDis += (i128)cntR[r] * suffLeft[r + 1];
    colDis *= 2;

    i128 dis = rowDis + colDis - both;
    i128 I = (i128)Rtot * Rtot - dis;
    i128 ans = I - 2 * C + Rtot;

    const long long MOD = 1000000007LL;
    long long out = (long long)(ans % MOD);
    if (out < 0) out += MOD;
    cout << out << "\n";
    return 0;
}
