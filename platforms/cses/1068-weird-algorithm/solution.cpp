#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    if (!(cin >> n)) return 0;

    while (n != 1) {
        cout << n << ' ';
        if (n & 1) {
            n = 3 * n + 1;
        } else {
            n >>= 1;
        }
    }
    cout << 1 << '\n';

    return 0;
}
