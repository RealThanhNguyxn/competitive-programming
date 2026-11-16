#include <bits/stdc++.h>
using namespace std;
long long floorSqrt(long long x) {
long long root = (long long)sqrtl((long double)x);
while ((root + 1) * (root + 1) <= x) {
++root;
}
while (root * root > x) {
--root;
}
return root;
}
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int t;
if (!(cin >> t)) {
return 0;
}
for (int testCase = 0; testCase < t; ++testCase) {
long long a;
long long b;
cin >> a >> b;
long long answer = floorSqrt(b) - floorSqrt(a - 1);
fout << answer << '\n';
}
fout.close();
return 0;
}
