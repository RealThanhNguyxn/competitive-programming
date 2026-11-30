#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s = "bigchadjeff";
    int t;
    cin >> t;
    while (t--) {
        int i;
        cin >> i;
        cout << s[i - 1] << '\n';
    }
    return 0;
}