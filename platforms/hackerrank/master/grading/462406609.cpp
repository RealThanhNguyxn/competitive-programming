#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    while (n--) {
        int g;
        cin >> g;

        if (g >= 38) {
            int next = ((g / 5) + 1) * 5;
            if (next - g < 3) g = next;
        }

        cout << g << "\n";
    }
    return 0;
}
