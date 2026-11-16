#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int n;
int p;
if (!(cin >> n)) {
return 0;
}
cin >> p;
int fromFront = p / 2;
int fromBack = n / 2 - p / 2;
int answer = min(fromFront, fromBack);
fout << answer << '\n';
fout.close();
return 0;
}
