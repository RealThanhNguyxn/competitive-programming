#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int n;
if (!(cin >> n)) {
return 0;
}
vector<int> arr(n);
for (int i = 0; i < n; ++i) {
cin >> arr[i];
}
sort(arr.begin(), arr.end());
for (int i = 0; i < n;) {
fout << (n - i) << '\n';
int j = i;
while (j < n && arr[j] == arr[i]) {
++j;
}
i = j;
}
fout.close();
return 0;
}
