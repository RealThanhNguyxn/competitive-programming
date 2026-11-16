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
int k;
cin >> n >> k;
int onTime = 0;
for (int i = 0; i < n; ++i) {
int arrival;
cin >> arrival;
if (arrival <= 0) {
++onTime;
}
}
fout << (onTime < k ? "YES" : "NO") << '\n';
}
fout.close();
return 0;
}
