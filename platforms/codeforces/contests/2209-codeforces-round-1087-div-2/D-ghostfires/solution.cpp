#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int r, g, b;
        cin >> r >> g >> b;

        int rg = 0, rb = 0, gb = 0;

        // Form the maximum number of different-color pairs.
        while ((r > 0) + (g > 0) + (b > 0) >= 2) {
            if (r <= g && r <= b) {
                ++gb;
                --g;
                --b;
            } else if (g <= r && g <= b) {
                ++rb;
                --r;
                --b;
            } else {
                ++rg;
                --r;
                --g;
            }
        }

        string ans;

        if (g > 0) {
            ans.push_back('G');

            while (rg--) {
                ans.push_back('R');
                ans.push_back('G');
            }

            bool used_gb = false;
            while (gb--) {
                ans.push_back('B');
                ans.push_back('G');
                used_gb = true;
            }

            if (used_gb) {
                while (rb--) {
                    ans.push_back('B');
                    ans.push_back('R');
                }
            } else {
                while (rb--) {
                    ans.push_back('R');
                    ans.push_back('B');
                }
            }
        } else if (r > 0) {
            ans.push_back('R');

            while (rg--) {
                ans.push_back('G');
                ans.push_back('R');
            }

            bool used_rb = false;
            while (rb--) {
                ans.push_back('B');
                ans.push_back('R');
                used_rb = true;
            }

            if (used_rb) {
                while (gb--) {
                    ans.push_back('B');
                    ans.push_back('G');
                }
            } else {
                while (gb--) {
                    ans.push_back('G');
                    ans.push_back('B');
                }
            }
        } else {
            if (b > 0) ans.push_back('B');

            while (gb--) {
                ans.push_back('G');
                ans.push_back('B');
            }

            bool used_rb = false;
            while (rb--) {
                ans.push_back('R');
                ans.push_back('B');
                used_rb = true;
            }

            if (used_rb) {
                while (rg--) {
                    ans.push_back('R');
                    ans.push_back('G');
                }
            } else {
                while (rg--) {
                    ans.push_back('G');
                    ans.push_back('R');
                }
            }
        }

        cout << ans << '\n';
    }

    return 0;
}