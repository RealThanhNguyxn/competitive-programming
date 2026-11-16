#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
string s;
string t;
int k;
if (!(cin >> s >> t >> k)) {
return 0;
}
int common = 0;
int limit = min(int(s.size()), int(t.size()));
while (common < limit && s[common] == t[common]) {
++common;
}
int minimum = int(s.size()) - common + int(t.size()) - common;
string answer;
if (k < minimum) {
answer = "No";
} else if ((k - minimum) % 2 == 0) {
answer = "Yes";
} else if (k >= int(s.size()) + int(t.size())) {
answer = "Yes";
} else {
answer = "No";
}
fout << answer << '\n';
fout.close();
return 0;
}
