#include <iostream>
using namespace std;

int main() {
    // Regression lines intersect at (mean_x, mean_y):
    //   4x - 5y + 33 = 0
    //   20x - 9y - 107 = 0
    double a1 = 4, b1 = -5, c1 = 33;
    double a2 = 20, b2 = -9, c2 = -107;
    double det = a1 * b2 - a2 * b1;
    double x = (b1 * c2 - b2 * c1) / det;
    double y = (a2 * c1 - a1 * c2) / det;
    cout << (long long)(x + 0.5) << "\n" << (long long)(y + 0.5);
    return 0;
}
