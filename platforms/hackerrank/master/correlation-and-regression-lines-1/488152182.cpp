#include <cmath>
#include <iomanip>
#include <iostream>
using namespace std;

int main() {
    // Regression of y on x: 3x + 4y + 8 = 0  ->  b_yx = -3/4
    // Regression of x on y: 4x + 3y + 7 = 0  ->  b_xy = -3/4
    double b_yx = -3.0 / 4.0;
    double b_xy = -3.0 / 4.0;
    double r = -sqrt(b_xy * b_yx);  // sign matches the slopes
    cout << fixed << setprecision(2) << r;
    return 0;
}
