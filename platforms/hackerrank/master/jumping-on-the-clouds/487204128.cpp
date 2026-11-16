#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int n;
if (!(cin >> n)) {
return 0;
}
vector<int> c(n);
for (int i = 0; i < n; ++i) {
cin >> c[i];
}
int jumps = 0;
int position = 0;
while (position < n - 1) {
if (position + 2 < n && c[position + 2] == 0) {
position += 2;
} else {
position += 1;
}
++jumps;
}
fout << jumps << '\n';
fout.close();
return 0;
}
