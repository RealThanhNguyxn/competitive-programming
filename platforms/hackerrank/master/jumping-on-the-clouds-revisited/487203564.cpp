#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int n;
int k;
if (!(cin >> n >> k)) {
return 0;
}
vector<int> c(n);
for (int i = 0; i < n; ++i) {
cin >> c[i];
}
int energy = 100;
int position = 0;
do {
position = (position + k) % n;
--energy;
if (c[position] == 1) {
energy -= 2;
}
} while (position != 0);
fout << energy << '\n';
fout.close();
return 0;
}
