#include <iostream>
using namespace std;

int main() {
    int A, B;
    cin >> A >> B;
    if (254 * A > 100 * B) {
        cout << "A\n";
    } else {
        cout << "B\n";
    }
    return 0;
}
