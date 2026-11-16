#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int d1;
int m1;
int y1;
int d2;
int m2;
int y2;
if (!(cin >> d1 >> m1 >> y1)) {
return 0;
}
cin >> d2 >> m2 >> y2;
int fine = 0;
if (y1 > y2) {
fine = 10000;
} else if (y1 == y2 && m1 > m2) {
fine = 500 * (m1 - m2);
} else if (y1 == y2 && m1 == m2 && d1 > d2) {
fine = 15 * (d1 - d2);
}
fout << fine << '\n';
fout.close();
return 0;
}
