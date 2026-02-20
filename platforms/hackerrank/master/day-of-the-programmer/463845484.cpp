#include <bits/stdc++.h>
using namespace std;

string dayOfProgrammer(int year) {
    // Case of transition year
    if (year == 1918) {
        return "26.09.1918";
    }
    
    bool leap = false;
    // Julian calendar (before 1918)
    if (year < 1918) {
        if (year % 4 == 0)
            leap = true;
    } else {
        // Gregorian calendar (after 1918)
        if ( (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0) )
            leap = true;
    }
    
    if (leap) {
        return "12.09." + to_string(year);
    } else {
        return "13.09." + to_string(year);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int year;
    cin >> year;
    cout << dayOfProgrammer(year) << "\n";
    return 0;
}
