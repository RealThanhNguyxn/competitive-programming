#include <cmath>
#include <iomanip>
#include <iostream>
using namespace std;

int main() {
    // y on x: 4x - 5y + 33 = 0  ->  b_yx = 4/5
    // x on y: 20x - 9y - 107 = 0  ->  b_xy = 9/20
    double b_yx = 4.0 / 5.0;
    double b_xy = 9.0 / 20.0;
    double r = sqrt(b_yx * b_xy);
    double sigma_x = 3.0;
    double sigma_y = b_yx * sigma_x / r;  // b_yx = r * sigma_y / sigma_x
    double var_y = sigma_y * sigma_y;
    cout << fixed << setprecision(1) << var_y;
    return 0;
}
