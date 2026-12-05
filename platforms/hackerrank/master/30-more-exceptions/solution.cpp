#include <bits/stdc++.h>
using namespace std;

class Calculator {
public:
    int power(int n, int p) {
        if (n < 0 || p < 0) throw invalid_argument("n and p should be non-negative");
        long long res = 1;
        for (int i = 0; i < p; i++) res *= n;
        return (int)res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, p;
        cin >> n >> p;

        Calculator myCalculator;
        try {
            int ans = myCalculator.power(n, p);
            cout << ans << "\n";
        } catch (exception &e) {
            cout << e.what() << "\n";
        }
    }
    return 0;
}
