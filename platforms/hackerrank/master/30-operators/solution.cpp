#include <bits/stdc++.h>
using namespace std;

int main() {
    double meal_cost;
    int tip_percent, tax_percent;
    cin >> meal_cost >> tip_percent >> tax_percent;

    double tip = meal_cost * tip_percent / 100.0;
    double tax = meal_cost * tax_percent / 100.0;
    long long total = llround(meal_cost + tip + tax);

    cout << total;
    return 0;
}
