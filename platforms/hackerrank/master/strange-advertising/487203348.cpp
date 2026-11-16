#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int n;
if (!(cin >> n)) {
return 0;
}
int shared = 5;
int cumulative = 0;
for (int day = 1; day <= n; ++day) {
int liked = shared / 2;
cumulative += liked;
shared = liked * 3;
}
fout << cumulative << '\n';
fout.close();
return 0;
}
