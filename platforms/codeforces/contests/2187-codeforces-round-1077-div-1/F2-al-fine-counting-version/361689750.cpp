#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 998244353LL;

static int a_arr[5005], b_arr[5005], pa[5005], pb[5005];
static int tvis[5005], cvis[5005], zvis[5005];
static vector<int> children_idx[5006];
static int cntsg[5006], wp[5006];

static vector<int> vec;
static long long dp[5006], tdp[5006];

static long long solve_vec() {
    int n = (int)vec.size();
    for (int i = 0; i <= n; i++) dp[i] = 0;
    for (int i = 0; i <= n; i++) tdp[i] = 0;
    dp[0] = 1;

    for (int i = 0; i < n; i++) {
        int add = vec[i]; // 0: forced leaf, 1: normal
        for (int j = 0; j < n; j++) {
            int k = j + add;
            if (k <= n) {
                tdp[k] += dp[j];
                if (tdp[k] >= MOD) tdp[k] -= MOD;
            }
        }
        long long csum = 0;
        for (int j = n; j >= 0; j--) {
            csum += tdp[j];
            csum %= MOD;
            dp[j] = csum;
            tdp[j] = 0;
        }
    }

    vec.clear();
    return dp[0];
}

static long long answer;

static void dfs(int t) {
    for (int i = 0; i < cntsg[t]; i++) vec.push_back(0);

    if (wp[t] == -1) {
        answer = (answer * solve_vec()) % MOD;
    } else {
        vec.push_back(1);
        dfs(wp[t]);
    }

    for (int u : children_idx[t]) {
        if (u == wp[t]) continue;
        vec.push_back(1);
        dfs(u);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;

        for (int i = 0; i < n; i++) {
            cin >> a_arr[i];
            a_arr[i]--;
            pa[a_arr[i]] = i;
        }
        for (int i = 0; i < n; i++) {
            cin >> b_arr[i];
            b_arr[i]--;
            pb[b_arr[i]] = i;
        }

        for (int i = 0; i < n; i++) tvis[i] = 0;

        for (int i = n - 1; i >= 0; i--) {
            int t = pb[a_arr[i]];
            cntsg[i] = 0;
            wp[i] = -1;

            for (int j = 0; j < n; j++) {
                cvis[j] = 0;
                zvis[j] = 0;
            }

            int ccnt = 0;
            int r = -1;
            for (int j = 0; i + j < n && t + j < n; j++) {
                int x = a_arr[i + j];
                if (cvis[x] == 0) ccnt++;
                cvis[x]++;
                if (cvis[x] == 0) ccnt--;

                int y = b_arr[t + j];
                if (cvis[y] == 0) ccnt++;
                cvis[y]--;
                if (cvis[y] == 0) ccnt--;

                if (ccnt == 0) {
                    zvis[i + j] = 1;
                    r = i + j;
                }
            }

            for (int j = i + 1; j <= r; j++) {
                if (tvis[j]) {
                    children_idx[i].push_back(j);
                    tvis[j] = 0;
                    if (zvis[j - 1]) {
                        cntsg[i]++;
                        wp[i] = j;
                    } else {
                        wp[i] = -1;
                    }
                }
            }
            if (wp[i] != -1) cntsg[i]--;
            tvis[i] = 1;
        }

        int super = n;
        cntsg[super] = 0;
        wp[super] = -1;

        for (int i = 0; i < n; i++) {
            cvis[i] = 0;
            zvis[i] = 0;
        }

        int ccnt = 0, r = -1;
        for (int i = 0; i < n; i++) {
            int x = a_arr[i];
            if (cvis[x] == 0) ccnt++;
            cvis[x]++;
            if (cvis[x] == 0) ccnt--;

            int y = b_arr[i];
            if (cvis[y] == 0) ccnt++;
            cvis[y]--;
            if (cvis[y] == 0) ccnt--;

            if (ccnt == 0) {
                zvis[i] = 1;
                r = i;
            }
        }

        for (int i = 0; i < n; i++) {
            if (tvis[i]) {
                children_idx[super].push_back(i);
                tvis[i] = 0;
                if (i == 0 || zvis[i - 1]) {
                    cntsg[super]++;
                    wp[super] = i;
                } else {
                    wp[super] = -1;
                }
            }
        }
        if (wp[super] != -1) cntsg[super]--;

        answer = 1;
        dfs(super);

        for (int i = 0; i <= n; i++) children_idx[i].clear();
        cout << answer % MOD << "\n";
    }
    return 0;
}
