#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int N = 5005;

int n;
int a[N], idd[N], mxRight[N];
int dp[N], suf[N];

void addmod(int &x, int v) {
    x += v;
    if (x >= MOD) x -= MOD;
}

int answer;

// Solve one "segment" [l, r] in the editorial sense.
// Already-processed child intervals are represented by mxRight[left] = right.
void calcSegment(int l, int r) {
    int cnt = 0;                 // number of abstract items processed
    dp[0] = 1;
    suf[0] = 1;

    while (true) {
        bool isChild = false;

        if (mxRight[l] == 0) {
            // one free position
            ++l;
        } else {
            // one already-solved child interval starting at l
            l = mxRight[l];
            isChild = true;
        }

        if (l > r) break;
        ++cnt;

        if (!isChild) {
            // free position: ndp[k] = sum_{t >= k-1} dp[t]
            for (int k = 1; k <= cnt; ++k) {
                dp[k] = suf[k - 1];
            }
            dp[0] = 0;
        } else {
            // child interval: ndp[k] = dp[k-1]
            for (int k = cnt; k >= 1; --k) {
                dp[k] = dp[k - 1];
            }
            dp[0] = 0;
        }

        suf[cnt + 1] = 0;
        for (int k = cnt; k >= 0; --k) {
            suf[k] = suf[k + 1] + dp[k];
            if (suf[k] >= MOD) suf[k] -= MOD;
        }
    }

    answer = 1LL * answer * suf[0] % MOD;
}

void solve() {
    cin >> n;
    for (int i = 0; i <= n; ++i) mxRight[i] = 0;
    for (int i = 1; i <= n; ++i) cin >> a[i];

    // Necessary condition: a[i] < i for fixed entries.
    for (int i = 1; i <= n; ++i) {
        if (a[i] >= i) {
            cout << 0 << '\n';
            return;
        }
    }

    // Forbidden pattern among fixed entries:
    // i < j and a[i] < a[j] < i  => impossible
    for (int i = 1; i <= n; ++i) {
        if (a[i] == -1) continue;
        for (int j = i + 1; j <= n; ++j) {
            if (a[j] == -1) continue;
            if (a[i] < a[j] && a[j] < i) {
                cout << 0 << '\n';
                return;
            }
        }
    }

    // Collect fixed positions and sort intervals [a[i], i] by length.
    int m = 0;
    for (int i = 1; i <= n; ++i) {
        if (a[i] != -1) idd[++m] = i;
    }

    sort(idd + 1, idd + m + 1, [&](int x, int y) {
        return (x - a[x]) < (y - a[y]);
    });

    answer = 1;

    // Process fixed intervals from inner to outer.
    for (int t = 1; t <= m; ++t) {
        int pos = idd[t];
        calcSegment(a[pos], pos - 1);
        mxRight[a[pos]] = pos;
    }

    // Final outer segment with sentinel 0.
    calcSegment(0, n);

    cout << answer << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}