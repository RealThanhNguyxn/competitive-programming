#include <cmath>
#include <iomanip>
#include <iostream>
using namespace std;

int main() {
    // P: mean 100, sd 8. S: mean 103, sd 4. R^2 = 0.4.
    // Slope of regression of P on S: b = r * (sd_P / sd_S), r = sqrt(R^2).
    double r = sqrt(0.4);
    double slope = r * (8.0 / 4.0);
    cout << fixed << setprecision(2) << slope;
    return 0;
}
