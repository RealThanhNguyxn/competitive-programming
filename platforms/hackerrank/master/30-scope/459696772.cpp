#include <bits/stdc++.h>
using namespace std;

class Difference {
private:
    vector<int> elements;

public:
    int maximumDifference;

    Difference(vector<int> arr) : elements(arr), maximumDifference(0) {}

    void computeDifference() {
        int mn = elements[0], mx = elements[0];
        for (int x : elements) {
            mn = min(mn, x);
            mx = max(mx, x);
        }
        maximumDifference = mx - mn;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    Difference d(a);
    d.computeDifference();

    cout << d.maximumDifference << "\n";
    return 0;
}
