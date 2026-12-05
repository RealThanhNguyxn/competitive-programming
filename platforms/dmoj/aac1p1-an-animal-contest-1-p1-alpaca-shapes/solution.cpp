#include <iostream>

using namespace std;

int main() {
    long long s, r;
    if (cin >> s >> r) {
        if (100 * s * s > 314 * r * r) {
            cout << "SQUARE\n";
        } else {
            cout << "CIRCLE\n";
        }
    }
    return 0;
}
