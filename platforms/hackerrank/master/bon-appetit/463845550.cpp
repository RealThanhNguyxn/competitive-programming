#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, k;
    cin >> n >> k;

    vector<int> bill(n);
    for (int i = 0; i < n; i++) {
        cin >> bill[i];
    }

    int b;
    cin >> b;

    int total = 0;
    for (int price : bill) {
        total += price;
    }

    // Subtract the item Anna didn't eat
    int annaTotal = (total - bill[k]) / 2;

    if (annaTotal == b) {
        cout << "Bon Appetit\n";
    } else {
        cout << (b - annaTotal) << "\n";
    }

    return 0;
}
