#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int b;
int n;
int m;
if (!(cin >> b >> n >> m)) {
return 0;
}
vector<int> keyboards(n);
for (int i = 0; i < n; ++i) {
cin >> keyboards[i];
}
vector<int> drives(m);
for (int i = 0; i < m; ++i) {
cin >> drives[i];
}
sort(drives.begin(), drives.end());
int best = -1;
for (int keyboard : keyboards) {
int remaining = b - keyboard;
if (remaining < 0) {
continue;
}
auto it = upper_bound(drives.begin(), drives.end(), remaining);
if (it == drives.begin()) {
continue;
}
--it;
best = max(best, keyboard + *it);
}
fout << best << '\n';
fout.close();
return 0;
}
