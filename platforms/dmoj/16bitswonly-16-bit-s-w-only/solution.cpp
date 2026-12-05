#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    while (n--) {
        long long a, b, p;
        cin >> a >> b >> p;
        if (a * b == p) {
            cout << "POSSIBLE DOUBLE SIGMA\n";
        } else {
            cout << "16 BIT S/W ONLY\n";
        }
    }
    return 0;
}
