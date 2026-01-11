#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int d1, m1, y1; // returned
    int d2, m2, y2; // due
    cin >> d1 >> m1 >> y1;
    cin >> d2 >> m2 >> y2;

    int fine = 0;

    if (y1 > y2) fine = 10000;
    else if (y1 == y2) {
        if (m1 > m2) fine = 500 * (m1 - m2);
        else if (m1 == m2 && d1 > d2) fine = 15 * (d1 - d2);
    }

    cout << fine << "\n";
    return 0;
}
