#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int t;
if (!(cin >> t)) {
return 0;
}
for (int testCase = 0; testCase < t; ++testCase) {
long long n;
long long m;
long long s;
cin >> n >> m >> s;
long long answer = (s + m - 2) % n + 1;
fout << answer << '\n';
}
fout.close();
return 0;
}
