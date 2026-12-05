#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int i;
int j;
int k;
if (!(cin >> i >> j >> k)) {
return 0;
}
int beautiful = 0;
for (int day = i; day <= j; ++day) {
int reversed = 0;
int remaining = day;
while (remaining > 0) {
reversed = reversed * 10 + remaining % 10;
remaining /= 10;
}
if (abs(day - reversed) % k == 0) {
++beautiful;
}
}
fout << beautiful << '\n';
fout.close();
return 0;
}
