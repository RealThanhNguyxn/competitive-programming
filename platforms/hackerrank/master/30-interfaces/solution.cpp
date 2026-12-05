#include <bits/stdc++.h>
using namespace std;

class AdvancedArithmetic {
public:
    virtual int divisorSum(int n) = 0; // pure virtual
};

class Calculator : public AdvancedArithmetic {
public:
    int divisorSum(int n) override {
        int sum = 0;
        for (int i = 1; i * i <= n; i++) {
            if (n % i == 0) {
                sum += i;
                int j = n / i;
                if (j != i) sum += j;
            }
        }
        return sum;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    AdvancedArithmetic* myCalculator = new Calculator();
    int sum = myCalculator->divisorSum(n);

    cout << "I implemented: AdvancedArithmetic\n";
    cout << sum << "\n";

    delete myCalculator;
    return 0;
}
