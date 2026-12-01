#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    int mishka = 0, chris = 0;
    for (int i = 0; i < n; i++) {
        int m, c;
        cin >> m >> c;
        if (m > c) mishka++;
        else if (c > m) chris++;
    }
    if (mishka > chris) cout << "Mishka\n";
    else if (chris > mishka) cout << "Chris\n";
    else cout << "Friendship is magic!^^\n";
    return 0;
}