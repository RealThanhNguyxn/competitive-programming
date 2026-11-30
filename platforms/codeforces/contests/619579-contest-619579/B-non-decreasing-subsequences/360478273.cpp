#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1'000'000'007;
static const int MAXK = 20;
static const int MAXMAT = MAXK * (MAXK + 1) / 2;

static inline int midx(int i, int j) { // 0 <= j <= i
    return i * (i + 1) / 2 + j;
}

struct Transform {
    int m[MAXMAT];
    int b[MAXK];

    inline void apply_to(int vec[MAXK], int K) const {
        int out[MAXK];
        for (int i = 0; i < K; i++) {
            long long s = 0;
            int base = i * (i + 1) / 2;
            for (int j = 0; j <= i; j++) {
                s += 1LL * m[base + j] * vec[j];
                if (s >= (1LL<<62)) s %= MOD; // chống tràn khi cộng nhiều lần (dù K<=20 thì gần như không cần)
            }
            int val = (int)(s % MOD);
            val += b[i];
            if (val >= MOD) val -= MOD;
            out[i] = val;
        }
        for (int i = 0; i < K; i++) vec[i] = out[i];
    }
};

// C = A ∘ B  (apply B then A)
static inline Transform compose(const Transform &A, const Transform &B, int K) {
    Transform C;
    for (int i = 0; i < K; i++) {
        int base_i = i * (i + 1) / 2;
        for (int j = 0; j <= i; j++) {
            long long s = 0;
            for (int k = j; k <= i; k++) {
                s += 1LL * A.m[midx(i, k)] * B.m[midx(k, j)];
                if (s >= (1LL<<62)) s %= MOD;
            }
            C.m[base_i + j] = (int)(s % MOD);
        }
    }

    for (int i = 0; i < K; i++) {
        long long s = 0;
        int base_i = i * (i + 1) / 2;
        for (int j = 0; j <= i; j++) {
            s += 1LL * A.m[base_i + j] * B.b[j];
            if (s >= (1LL<<62)) s %= MOD;
        }
        int val = (int)(s % MOD);
        val += A.b[i];
        if (val >= MOD) val -= MOD;
        C.b[i] = val;
    }
    return C;
}

static inline Transform base_transform_for_value(int x0, int K) {
    Transform T;
    memset(&T, 0, sizeof(T));
    for (int i = 0; i < K; i++) T.m[midx(i, i)] = 1;
    for (int i = x0; i < K; i++) {
        int idx = midx(i, x0);
        int v = T.m[idx] + 1;
        if (v >= MOD) v -= MOD;
        T.m[idx] = v;
        T.b[i] = 1;
    }
    return T;
}

struct BlockData {
    int L, R, len;
    vector<int> off;
    vector<int> ans;
    Transform full;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int N, K;
        cin >> N >> K;
        vector<int> A(N + 1);
        for (int i = 1; i <= N; i++) cin >> A[i];

        const int Bsz = 200;
        int numBlocks = (N + Bsz - 1) / Bsz;

        vector<BlockData> blocks(numBlocks);
        vector<int> blockId(N + 1);
        for (int b = 0; b < numBlocks; b++) {
            int L = b * Bsz + 1;
            int R = min(N, (b + 1) * Bsz);
            blocks[b].L = L;
            blocks[b].R = R;
            blocks[b].len = R - L + 1;
            for (int i = L; i <= R; i++) blockId[i] = b;
        }

        vector<Transform> baseT(K + 1);
        for (int v = 1; v <= K; v++) baseT[v] = base_transform_for_value(v - 1, K);

        vector<Transform> prefT(N + 1);
        vector<array<int, MAXK>> leftVec(N + 1);

        for (int b = 0; b < numBlocks; b++) {
            int L = blocks[b].L, R = blocks[b].R, len = blocks[b].len;

            Transform cur = baseT[A[L]];
            prefT[L] = cur;
            for (int i = L + 1; i <= R; i++) {
                cur = compose(baseT[A[i]], cur, K);
                prefT[i] = cur;
            }
            blocks[b].full = cur;

            Transform suf = baseT[A[R]];
            for (int j = 0; j < K; j++) leftVec[R][j] = suf.b[j];
            for (int i = R - 1; i >= L; i--) {
                suf = compose(suf, baseT[A[i]], K);
                for (int j = 0; j < K; j++) leftVec[i][j] = suf.b[j];
            }

            blocks[b].off.assign(len + 1, 0);
            for (int i = 1; i <= len; i++) blocks[b].off[i] = blocks[b].off[i - 1] + (len - (i - 1));
            blocks[b].ans.assign(blocks[b].off[len], 0);

            for (int l0 = 0; l0 < len; l0++) {
                int P[MAXK] = {0};
                int baseIdx = blocks[b].off[l0];
                for (int r0 = l0; r0 < len; r0++) {
                    int val = A[L + r0] - 1;
                    int add = P[val] + 1;
                    if (add >= MOD) add -= MOD;
                    for (int i = val; i < K; i++) {
                        int s = P[i] + add;
                        if (s >= MOD) s -= MOD;
                        P[i] = s;
                    }
                    int ans = 1 + P[K - 1];
                    if (ans >= MOD) ans -= MOD;
                    blocks[b].ans[baseIdx + (r0 - l0)] = ans;
                }
            }
        }

        int LOGB = 1;
        while ((1 << LOGB) <= numBlocks) LOGB++;
        vector<vector<Transform>> blkPow(LOGB, vector<Transform>(numBlocks));
        for (int b = 0; b < numBlocks; b++) blkPow[0][b] = blocks[b].full;
        for (int p = 1; p < LOGB; p++) {
            int step = 1 << (p - 1);
            for (int b = 0; b + (1 << p) <= numBlocks; b++) {
                blkPow[p][b] = compose(blkPow[p - 1][b + step], blkPow[p - 1][b], K);
            }
        }

        auto apply_blocks = [&](int lB, int rB, int vec[MAXK]) {
            int pos = lB;
            int len = rB - lB + 1;
            for (int p = LOGB - 1; p >= 0; p--) {
                int take = 1 << p;
                if (take <= len) {
                    blkPow[p][pos].apply_to(vec, K);
                    pos += take;
                    len -= take;
                }
            }
        };

        int Q;
        cin >> Q;
        while (Q--) {
            int L, R;
            cin >> L >> R;
            int bL = blockId[L], bR = blockId[R];

            if (bL == bR) {
                int localL = L - blocks[bL].L;
                int localR = R - blocks[bL].L;
                int idx = blocks[bL].off[localL] + (localR - localL);
                cout << blocks[bL].ans[idx] << "\n";
            } else {
                int vec[MAXK];
                for (int i = 0; i < K; i++) vec[i] = leftVec[L][i];

                if (bL + 1 <= bR - 1) apply_blocks(bL + 1, bR - 1, vec);

                prefT[R].apply_to(vec, K);

                int ans = 1 + vec[K - 1];
                if (ans >= MOD) ans -= MOD;
                cout << ans << "\n";
            }
        }
    }
    return 0;
}
