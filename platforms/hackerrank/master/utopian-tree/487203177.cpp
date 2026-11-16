#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int t;
if (!(cin >> t)) {
return 0;
}
for (int testCase = 0; testCase < t; ++testCase) {
int n;
cin >> n;
long long height = 1;
for (int cycle = 1; cycle <= n; ++cycle) {
if (cycle % 2 == 1) {
height *= 2;
} else {
height += 1;
}
}
fout << height << '\n';
}
fout.close();
return 0;
}
