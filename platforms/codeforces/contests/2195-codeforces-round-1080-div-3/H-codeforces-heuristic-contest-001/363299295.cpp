#include <bits/stdc++.h>
using namespace std;

struct Point {
    int x, y;
};

static const string base9[9] = {
    "AABBCCDEE",
    "ABFFCDDGE",
    "HHFIJKLLG",
    "MHIJJKKLG",
    "MMINNOOPP",
    "QRNSOTTUP",
    "QRRSSTVUU",
    "WQXXYVVZ_",
    "WWXYYZZ__"
};

static vector<array<Point,3>> build_base_9x9() {
    // Group 9x9 points by character; each character appears exactly 3 times.
    map<char, vector<Point>> mp;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            mp[base9[i][j]].push_back(Point{i + 1, j + 1});
        }
    }
    vector<array<Point,3>> res;
    res.reserve(27);
    for (auto &kv : mp) {
        auto &v = kv.second;
        // Should be exactly 3 points for every key
        res.push_back({v[0], v[1], v[2]});
    }
    return res;
}

static void solve_one(int n) {
    if (n == 1) {
        cout << 2 << "\n";
        cout << "1 1 1 2 2 1\n";
        cout << "2 3 3 2 3 3\n";
        return;
    }

    int N = 3 * n;

    if (n % 2 == 0) {
        cout << 3LL * n * n << "\n";
        long long cnt = 0;

        for (int i = 1; i <= N; i += 3) {
            for (int j = 1; j <= N; j += 2) {
                // Triangle 1
                cout << i << " " << j << " " << i << " " << (j + 1) << " " << (i + 1) << " " << j << "\n";
                // Triangle 2
                cout << (i + 1) << " " << (j + 1) << " " << (i + 2) << " " << (j + 1) << " " << (i + 2) << " " << j << "\n";
                cnt += 2;
            }
        }
        // Should hit the maximum
        // assert(cnt == 3LL * n * n);
    } else {
        cout << 3LL * n * n << "\n";
        long long cnt = 0;

        // Put a precomputed optimal packing in the top-left 9x9 (works as the "odd core")
        auto base = build_base_9x9();
        for (auto &t : base) {
            cout << t[0].x << " " << t[0].y << " "
                 << t[1].x << " " << t[1].y << " "
                 << t[2].x << " " << t[2].y << "\n";
            cnt++;
        }

        // Fill the remaining columns to the right of y=9, for x in [1..9] in blocks of 3 rows
        for (int i = 1; i <= 9; i += 3) {
            for (int j = 10; j <= N; j += 2) {
                // Triangle 1
                cout << i << " " << j << " " << i << " " << (j + 1) << " " << (i + 1) << " " << j << "\n";
                // Triangle 2 (slightly different orientation)
                cout << (i + 1) << " " << (j + 1) << " " << (i + 2) << " " << j << " " << (i + 2) << " " << (j + 1) << "\n";
                cnt += 2;
            }
        }

        // Fill the remaining rows below x=9, for y in blocks of 3 columns
        for (int i = 10; i <= N; i += 2) {
            for (int j = 1; j <= N; j += 3) {
                // Triangle 1
                cout << i << " " << j << " " << i << " " << (j + 1) << " " << (i + 1) << " " << j << "\n";
                // Triangle 2
                cout << (i + 1) << " " << (j + 1) << " " << (i + 1) << " " << (j + 2) << " " << i << " " << (j + 2) << "\n";
                cnt += 2;
            }
        }

        // assert(cnt == 3LL * n * n);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        solve_one(n);
    }
    return 0;
}
