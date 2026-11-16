#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int q;
if (!(cin >> q)) {
return 0;
}
for (int query = 0; query < q; ++query) {
int x;
int y;
int z;
cin >> x >> y >> z;
int distanceA = abs(x - z);
int distanceB = abs(y - z);
string answer;
if (distanceA == distanceB) {
answer = "Mouse C";
} else if (distanceA < distanceB) {
answer = "Cat A";
} else {
answer = "Cat B";
}
fout << answer << '\n';
}
fout.close();
return 0;
}
