#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int steps;
if (!(cin >> steps)) {
return 0;
}
string path;
cin >> path;
int level = 0;
int valleys = 0;
for (char step : path) {
if (step == 'U') {
++level;
if (level == 0) {
++valleys;
}
} else {
--level;
}
}
fout << valleys << '\n';
fout.close();
return 0;
}
