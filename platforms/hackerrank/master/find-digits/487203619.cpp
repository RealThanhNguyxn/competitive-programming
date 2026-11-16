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
int count = 0;
int remaining = n;
while (remaining > 0) {
int digit = remaining % 10;
remaining /= 10;
if (digit != 0 && n % digit == 0) {
++count;
}
}
fout << count << '\n';
}
fout.close();
return 0;
}
