#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a, b;
    cin >> a >> b;

    if (b >= 2 * a) {
        cout << -1 << '\n';
        return 0;
    }

    int diff = 2 * a - b;
    int n = 1;
    while (diff < a) {
        diff <<= 1;
        ++n;
    }

    cout << n << '\n';
    return 0;
}
