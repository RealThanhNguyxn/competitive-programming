#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int n;
if (!(cin >> n)) {
return 0;
}
vector<int> p(n + 1);
for (int i = 1; i <= n; ++i) {
cin >> p[i];
}
vector<int> position(n + 1);
for (int i = 1; i <= n; ++i) {
position[p[i]] = i;
}
for (int x = 1; x <= n; ++x) {
int y = position[position[x]];
fout << y << '\n';
}
fout.close();
return 0;
}
