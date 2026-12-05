#include <bits/stdc++.h>
using namespace std;
int main() {
ofstream fout(getenv("OUTPUT_PATH"));
int n;
if (!(cin >> n)) {
return 0;
}
vector<int> digits;
digits.push_back(1);
for (int factor = 2; factor <= n; ++factor) {
long long carry = 0;
for (int index = 0; index < int(digits.size()); ++index) {
long long product = (long long)digits[index] * factor + carry;
digits[index] = int(product % 1000000000);
carry = product / 1000000000;
}
while (carry > 0) {
digits.push_back(int(carry % 1000000000));
carry /= 1000000000;
}
}
fout << digits.back();
for (int index = int(digits.size()) - 2; index >= 0; --index) {
fout << setw(9) << setfill('0') << digits[index];
}
fout << '\n';
fout.close();
return 0;
}
