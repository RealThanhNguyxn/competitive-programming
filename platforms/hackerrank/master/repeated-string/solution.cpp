#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
string s;
long long n;
if (!(cin >> s)) {
return 0;
}
cin >> n;
long long countA = 0;
for (char c : s) {
if (c == 'a') {
++countA;
}
}
long long fullRepeats = n / (long long)s.size();
long long remainder = n % (long long)s.size();
long long answer = fullRepeats * countA;
for (long long i = 0; i < remainder; ++i) {
if (s[i] == 'a') {
++answer;
}
}
fout << answer << '\n';
fout.close();
return 0;
}
