#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const long long n = 3;      // A is 3x3
    const long long detA = 5;   // |A| = 5
    long long detAt = detA;                       // |A^T| = |A|
    long long det2A = detA;
    for (long long i = 0; i < n; i++) det2A *= 2; // |2A| = 2^n |A|
    cout << detAt << "\n" << det2A << "\n";
    return 0;
}
