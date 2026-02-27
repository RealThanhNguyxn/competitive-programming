#include <bits/stdc++.h>
using namespace std;

static const int MAXV = 1000000 + 5;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    static vector<int> inQMark(MAXV, 0);
    static vector<int> initMark(MAXV, 0);

    int caseTimer = 0;
    int initTimer = 0;

    while (T--) {
        ++caseTimer;

        int n;
        cin >> n;

        vector<vector<int>> a(n);
        vector<char> used(n, 0);

        for (int i = 0; i < n; i++) {
            int l;
            cin >> l;
            vector<int> v(l);
            for (int j = 0; j < l; j++) cin >> v[j];

            reverse(v.begin(), v.end());

            ++initTimer;
            vector<int> uniq;
            uniq.reserve(v.size());
            for (int x : v) {
                if (initMark[x] != initTimer) {
                    initMark[x] = initTimer;
                    uniq.push_back(x);
                }
            }
            a[i].swap(uniq);
        }

        auto filterVec = [&](vector<int> &v) {
            if (v.empty()) return;
            vector<int> nv;
            nv.reserve(v.size());
            for (int x : v) {
                if (inQMark[x] != caseTimer) nv.push_back(x);
            }
            v.swap(nv);
        };

        vector<int> ans;
        ans.reserve(3000);

        for (int step = 0; step < n; step++) {
            int id = -1;
            for (int i = 0; i < n; i++) {
                if (!used[i]) {
                    if (id == -1 || a[i] < a[id]) id = i;
                }
            }

            for (int x : a[id]) {
                if (inQMark[x] != caseTimer) {
                    inQMark[x] = caseTimer;
                    ans.push_back(x);
                }
            }

            used[id] = 1;
            a[id].clear();

            for (int j = 0; j < n; j++) {
                if (!used[j]) filterVec(a[j]);
            }
        }

        for (int i = 0; i < (int)ans.size(); i++) {
            if (i) cout << ' ';
            cout << ans[i];
        }
        cout << "\n";
    }

    return 0;
}