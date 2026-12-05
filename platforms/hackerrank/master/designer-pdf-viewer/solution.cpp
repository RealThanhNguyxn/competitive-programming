#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> h(26);
    for (int i = 0; i < 26; i++) {
        cin >> h[i];
    }

    string word;
    cin >> word;

    int mx = 0;
    for (char c : word) {
        mx = max(mx, h[c - 'a']);
    }

    cout << mx * (int)word.size() << "\n";
    return 0;
}
