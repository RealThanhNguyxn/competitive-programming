#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int n;
int k;
if (!(cin >> n >> k)) {
return 0;
}
vector<long long> remainderCount(k, 0);
for (int i = 0; i < n; ++i) {
long long value;
cin >> value;
++remainderCount[value % k];
}
long long answer = 0;
if (remainderCount[0] > 0) {
answer += 1;
}
for (int r = 1; r * 2 < k; ++r) {
answer += max(remainderCount[r], remainderCount[k - r]);
}
if (k % 2 == 0 && remainderCount[k / 2] > 0) {
answer += 1;
}
fout << answer << '\n';
fout.close();
return 0;
}
