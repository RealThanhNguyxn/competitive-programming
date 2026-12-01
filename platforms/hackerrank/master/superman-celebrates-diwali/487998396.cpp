#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    int H;
    int I;
    if (!(cin >> N >> H >> I)) {
        return 0;
    }
    vector<vector<int>> cnt(N, vector<int>(H + 1, 0));
    for (int b = 0; b < N; b++) {
        int u;
        cin >> u;
        for (int j = 0; j < u; j++) {
            int f;
            cin >> f;
            if (f >= 0 && f <= H) {
                cnt[b][f]++;
            }
        }
    }
    vector<int> best1(H + 1, 0);
    vector<int> best2(H + 1, 0);
    vector<int> argmax(H + 1, -1);
    vector<int> dpPrev(N, 0);
    vector<int> dpCur(N, 0);
    for (int f = 0; f <= H; f++) {
        for (int b = 0; b < N; b++) {
            int val = cnt[b][f];
            int down = 0;
            if (f > 0) {
                down = dpPrev[b];
            }
            int sw = 0;
            int g = f - I;
            if (g >= 0) {
                if (argmax[g] != b) {
                    sw = best1[g];
                } else {
                    sw = best2[g];
                }
            }
            int add = down;
            if (sw > add) {
                add = sw;
            }
            dpCur[b] = val + add;
        }
        int b1 = 0;
        int b2 = 0;
        int am = -1;
        for (int b = 0; b < N; b++) {
            if (dpCur[b] > b1) {
                b2 = b1;
                b1 = dpCur[b];
                am = b;
            } else if (dpCur[b] > b2) {
                b2 = dpCur[b];
            }
        }
        best1[f] = b1;
        best2[f] = b2;
        argmax[f] = am;
        dpPrev = dpCur;
    }
    int ans = 0;
    for (int b = 0; b < N; b++) {
        if (dpPrev[b] > ans) {
            ans = dpPrev[b];
        }
    }
    cout << ans << "\n";   
    return 0;
}
