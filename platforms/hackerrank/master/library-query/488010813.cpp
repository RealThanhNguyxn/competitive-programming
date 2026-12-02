#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) {
        return 0;
    }
    const int MAXV = 1000;
    for (int tc = 0; tc < T; ++tc) {
        int N;
        cin >> N;
        vector<int> a(N);
        for (int i = 0; i < N; ++i) {
            cin >> a[i];
        }
        int blockSize = 100;
        int blockCount = (N + blockSize - 1) / blockSize;
        vector<vector<int>> blockFreq(blockCount, vector<int>(MAXV + 1, 0));
        for (int i = 0; i < N; ++i) {
            blockFreq[i / blockSize][a[i]]++;
        }
        int Q;
        cin >> Q;
        vector<int> freq(MAXV + 1, 0);
        for (int qi = 0; qi < Q; ++qi) {
            int type;
            cin >> type;
            if (type == 1) {
                int x;
                int k;
                cin >> x >> k;
                --x;
                int b = x / blockSize;
                blockFreq[b][a[x]]--;
                a[x] = k;
                blockFreq[b][a[x]]++;
            } else {
                int x;
                int y;
                int k;
                cin >> x >> y >> k;
                --x;
                --y;
                fill(freq.begin(), freq.end(), 0);
                int bx = x / blockSize;
                int by = y / blockSize;
                if (bx == by) {
                    for (int i = x; i <= y; ++i) {
                        freq[a[i]]++;
                    }
                } else {
                    int endBx = (bx + 1) * blockSize - 1;
                    for (int i = x; i <= endBx; ++i) {
                        freq[a[i]]++;
                    }
                    for (int b = bx + 1; b <= by - 1; ++b) {
                        for (int v = 1; v <= MAXV; ++v) {
                            freq[v] += blockFreq[b][v];
                        }
                    }
                    int startBy = by * blockSize;
                    for (int i = startBy; i <= y; ++i) {
                        freq[a[i]]++;
                    }
                }
                int cumulative = 0;
                int answer = 1;
                for (int v = 1; v <= MAXV; ++v) {
                    cumulative += freq[v];
                    if (cumulative >= k) {
                        answer = v;
                        break;
                    }
                }
                cout << answer << '\n';
            }
        }
    }    return 0;
}
