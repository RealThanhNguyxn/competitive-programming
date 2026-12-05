#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<double> allLum;
    string line;
    long long total = 0;
    double sumLum = 0;
    long long dark50 = 0;
    while (getline(cin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string tok;
        while (ss >> tok) {
            int b, g, r;
            char c1, c2;
            stringstream ts(tok);
            if (ts >> b >> c1 >> g >> c2 >> r) {
                double lum = 0.114 * b + 0.587 * g + 0.299 * r;
                allLum.push_back(lum);
                sumLum += lum;
                total++;
                if (lum < 50) dark50++;
            }
        }
    }

    if (total == 0) {
        cout << "day\n";
        return 0;
    }

    sort(allLum.begin(), allLum.end());
    double median = allLum[total / 2];
    double meanLum = sumLum / total;
    double fracDark = (double)dark50 / total;

    bool day = (median >= 70.0) || (meanLum >= 85.0 && fracDark <= 0.30);
    cout << (day ? "day" : "night") << "\n";
    return 0;
}
