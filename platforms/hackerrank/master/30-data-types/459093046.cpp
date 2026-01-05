#include <bits/stdc++.h>
using namespace std;

int main() {
    int i = 4;
    double d = 4.0;
    string s = "HackerRank ";

    int i2;
    double d2;
    string s2;

    cin >> i2;
    cin >> d2;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, s2);

    cout << (i + i2) << "\n";
    cout << fixed << setprecision(1) << (d + d2) << "\n";
    cout << s + s2 << "\n";

    return 0;
}
