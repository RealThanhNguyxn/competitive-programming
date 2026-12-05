#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    long long r;
    cin >> m >> n >> r;

    vector<vector<int>> a(m, vector<int>(n));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) cin >> a[i][j];
    }

    int layers = min(m, n) / 2;
    for (int l = 0; l < layers; l++) {
        int top = l, left = l, bottom = m - 1 - l, right = n - 1 - l;

        vector<int> v;
        v.reserve(2 * ((bottom - top) + (right - left)));

        for (int j = left; j <= right; j++) v.push_back(a[top][j]);
        for (int i = top + 1; i <= bottom - 1; i++) v.push_back(a[i][right]);
        for (int j = right; j >= left; j--) v.push_back(a[bottom][j]);
        for (int i = bottom - 1; i >= top + 1; i--) v.push_back(a[i][left]);

        int len = (int)v.size();
        int k = (int)(r % len);
        rotate(v.begin(), v.begin() + k, v.end());

        int idx = 0;
        for (int j = left; j <= right; j++) a[top][j] = v[idx++];
        for (int i = top + 1; i <= bottom - 1; i++) a[i][right] = v[idx++];
        for (int j = right; j >= left; j--) a[bottom][j] = v[idx++];
        for (int i = bottom - 1; i >= top + 1; i--) a[i][left] = v[idx++];
    }

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (j) cout << ' ';
            cout << a[i][j];
        }
        cout << '\n';
    }

    return 0;
}
