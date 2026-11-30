#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int MAXN = 50;
static const int MAXK = 1000;
static const int MAXM = 1296000 + 5;

using i128 = __int128_t;

struct HashMap128 {
    static const int B = 1919839;

    struct Node {
        int next;
        i128 key;
        int val;
    };

    int head[B];
    vector<Node> e;

    HashMap128() {
        memset(head, -1, sizeof(head));
        e.reserve(4000000);
    }

    inline int bucket(i128 x) const {
        return (int)(x % B);
    }

    inline int &operator[](i128 key) {
        int h = bucket(key);
        for (int i = head[h]; i != -1; i = e[i].next) {
            if (e[i].key == key) return e[i].val;
        }
        e.push_back({head[h], key, 0});
        head[h] = (int)e.size() - 1;
        return e.back().val;
    }
} id;

int n, k;
int r[MAXN + 1];
int C[MAXN + 1][MAXN + 1];

int parentState[MAXM];
int removeOne[MAXM][MAXN + 1];
int ways[MAXM];
int ans[MAXK + 5];

unsigned char stateCnt[MAXM][MAXN + 1];
unsigned char support[MAXM][MAXN + 1];
unsigned char curCnt[MAXN + 1];
unsigned char curSupport[MAXN + 1];

unsigned char sumVal[MAXM];
unsigned char nonZeroLabels[MAXM];
unsigned char depthMemo[MAXM];

int stateCount;
int supportLen;
int oneState;

inline void addmod(int &x, int y) {
    x += y;
    if (x >= MOD) x -= MOD;
    if (x < 0) x += MOD;
}

void enumerateStates(int p, int usedSum) {
    if (p > n) {
        ++stateCount;
        memcpy(stateCnt[stateCount], curCnt, sizeof(curCnt));
        memcpy(support[stateCount], curSupport, sizeof(curSupport));
        return;
    }

    for (int x = 0; usedSum + p * x <= n; ++x) {
        curCnt[p] = (unsigned char)x;

        if (x) curSupport[++supportLen] = (unsigned char)p;
        enumerateStates(p + 1, usedSum + p * x);
        if (x) curSupport[supportLen--] = 0;
    }

    curCnt[p] = 0;
}

inline i128 encode(unsigned char a[]) {
    i128 h = 0;
    for (int i = 1; i <= n; ++i) {
        h <<= 1;
        h |= 1;
        h <<= a[i];
    }
    return h;
}

unsigned char getDepth(int s) {
    if (depthMemo[s]) return depthMemo[s];
    depthMemo[s] = (unsigned char)(getDepth(parentState[s]) + 1);
    return depthMemo[s];
}

int main() {
    for (int i = 0; i <= MAXN; ++i) {
        C[i][0] = C[i][i] = 1;
        for (int j = 1; j < i; ++j) {
            C[i][j] = C[i - 1][j] + C[i - 1][j - 1];
            if (C[i][j] >= MOD) C[i][j] -= MOD;
        }
    }

    int T;
    scanf("%d", &T);

    while (T--) {
        scanf("%d%d", &n, &k);
        for (int i = 1; i <= n; ++i) {
            scanf("%d", &r[i]);
        }

        stateCount = 0;
        supportLen = 0;
        oneState = 0;

        memset(curCnt, 0, sizeof(curCnt));
        memset(curSupport, 0, sizeof(curSupport));

        enumerateStates(1, 0);

        memset(depthMemo, 0, (stateCount + 1) * sizeof(depthMemo[0]));
        memset(ways, 0, (stateCount + 1) * sizeof(ways[0]));
        memset(ans, 0, (k + 1) * sizeof(ans[0]));

        for (int s = 1; s <= stateCount; ++s) {
            i128 code = encode(stateCnt[s]);
            id[code] = s;
        }

        for (int s = 1; s <= stateCount; ++s) {
            i128 code = encode(stateCnt[s]);

            for (int idx = 1; support[s][idx]; ++idx) {
                int x = support[s][idx];

                int bitPos = -1;
                for (int j = n; j >= 1; --j) {
                    bitPos += stateCnt[s][j] + 1;
                    if (j == x) break;
                }

                i128 lowerMask = ((i128)1 << bitPos) - 1;
                i128 removed =
                    ((code >> bitPos) << (bitPos - 1)) |
                    (code & lowerMask);

                removeOne[s][x] = id[removed];
            }
        }

        for (int s = 1; s <= stateCount; ++s) {
            unsigned char tmp[MAXN + 1] = {};
            int sm = 0;
            int ct = 0;

            for (int x = 1; x <= n; ++x) {
                tmp[stateCnt[s][x]]++;
                sm += x * stateCnt[s][x];
                ct += stateCnt[s][x];
            }

            sumVal[s] = (unsigned char)sm;
            nonZeroLabels[s] = (unsigned char)ct;

            if (sm == 1) oneState = s;

            parentState[s] = id[encode(tmp)];
        }

        depthMemo[1] = 1;
        depthMemo[oneState] = 1;

        ways[1] = 1;

        int availablePositions = 0;

        for (int value = n; value >= 1; --value) {
            for (int pos = 1; pos <= n; ++pos) {
                if (r[pos] == value) ++availablePositions;
            }

            int processedLabels = n - value + 1;

            for (int s = stateCount; s >= 1; --s) {
                if (nonZeroLabels[s] > processedLabels) continue;
                if (sumVal[s] > availablePositions) continue;

                for (int idx = 1; support[s][idx]; ++idx) {
                    int freq = support[s][idx];
                    int prev = removeOne[s][freq];

                    if (!ways[prev]) continue;

                    int freePositions = availablePositions - sumVal[s] + freq;
                    int add = (long long)ways[prev] * C[freePositions][freq] % MOD;

                    addmod(ways[s], add);
                }
            }
        }

        for (int s = 2; s <= stateCount; ++s) {
            int g = (int)getDepth(s) + 2;
            if (g <= k) addmod(ans[g], ways[s]);
        }

        int canPlaceOne = 0;
        for (int i = 1; i <= n; ++i) {
            canPlaceOne += (r[i] > 0);
        }

        if (3 <= k) addmod(ans[3], MOD - canPlaceOne);
        if (2 <= k) addmod(ans[2], canPlaceOne - (r[1] > 0));
        if (1 <= k) addmod(ans[1], 1 + (r[1] > 0));

        for (int i = 1; i <= k; ++i) {
            printf("%d%c", ans[i], " \n"[i == k]);
        }
    }

    return 0;
}