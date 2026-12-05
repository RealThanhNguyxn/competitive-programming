#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    int ans = n;
    for (int i = 1; i < n; ++i) {
        int x;
        cin >> x;
        ans ^= i ^ x;
    }

    cout << ans << '\n';

    return 0;
}
