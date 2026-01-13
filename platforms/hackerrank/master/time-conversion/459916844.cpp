#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s; // e.g. 07:05:45PM

    string ampm = s.substr(8, 2);
    int hh = stoi(s.substr(0, 2));
    string rest = s.substr(2, 6); // ":mm:ss"

    if (ampm == "AM") {
        if (hh == 12) hh = 0;
    } else { // PM
        if (hh != 12) hh += 12;
    }

    cout << setw(2) << setfill('0') << hh << rest;
    return 0;
}
