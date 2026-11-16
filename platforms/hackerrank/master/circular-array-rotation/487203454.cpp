#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int n;
int k;
int q;
if (!(cin >> n >> k >> q)) {
return 0;
}
vector<int> a(n);
for (int i = 0; i < n; ++i) {
cin >> a[i];
}
int rotation = k % n;
for (int query = 0; query < q; ++query) {
int index;
cin >> index;
int original = (index - rotation + n) % n;
fout << a[original] << '\n';
}
fout.close();
return 0;
}
