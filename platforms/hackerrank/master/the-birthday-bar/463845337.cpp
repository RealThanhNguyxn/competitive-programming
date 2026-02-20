#include <bits/stdc++.h>
using namespace std;

int birthday(vector<int> s, int d, int m) {
    int n = s.size();
    if (m > n) return 0;

    int count = 0;
    int current_sum = 0;

    // sum of first m elements
    for (int i = 0; i < m; i++) {
        current_sum += s[i];
    }
    if (current_sum == d) count++;

    // sliding window
    for (int i = m; i < n; i++) {
        current_sum += s[i] - s[i - m];
        if (current_sum == d)
            count++;
    }

    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;
    vector<int> s(n);
    for (int i = 0; i < n; i++) {
        cin >> s[i];
    }

    int d, m;
    cin >> d >> m;

    cout << birthday(s, d, m) << "\n";
    return 0;
}
