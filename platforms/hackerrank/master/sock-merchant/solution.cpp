#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int n;
if (!(cin >> n)) {
return 0;
}
int counts[101] = {};
for (int i = 0; i < n; ++i) {
int color;
cin >> color;
counts[color]++;
}
int pairs = 0;
for (int count : counts) {
pairs += count / 2;
}
fout << pairs << '\n';
fout.close();
return 0;
}
