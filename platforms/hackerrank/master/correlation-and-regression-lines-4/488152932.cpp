#include <iomanip>
#include <iostream>
using namespace std;

int main() {
    // Regression of x on y: 20x - 9y - 107 = 0. Estimate x at y = 7.
    double y = 7.0;
    double x = (9.0 * y + 107.0) / 20.0;
    cout << fixed << setprecision(1) << x;
    return 0;
}
