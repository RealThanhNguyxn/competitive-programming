#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <unordered_map>
#include <functional>
using namespace std;


int main() {
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) {
        return 0;
    }
    string out;
    for (int tc = 0; tc < T; tc++) {
        long long N;
        long long K;
        cin >> N >> K;
        long long r = K < N - 1 ? K : N - 1;
        if (N == 1) {
            r = 0;
        }
        __int128 comb = 1;
        long long nn = N + K - 1;
        for (long long i = 1; i <= r; i++) {
            comb = comb * (nn - i + 1) / i;
            if (comb > 200000) {
                break;
            }
        }
        long long M = (long long)comb;
        vector<long long> S(M);
        for (long long i = 0; i < M; i++) {
            cin >> S[i];
        }
        sort(S.begin(), S.end());
        unordered_map<long long, int> freq;
        freq.reserve(M * 2 + 10);
        vector<long long> uniq;
        uniq.reserve(M);
        for (long long i = 0; i < M; i++) {
            if (i == 0 || S[i] != S[i - 1]) {
                uniq.push_back(S[i]);
            }
            freq[S[i]]++;
        }
        size_t ptr = 0;
        auto getMin = [&]() -> long long {
            while (ptr < uniq.size() && freq[uniq[ptr]] == 0) {
                ptr++;
            }
            return uniq[ptr];
        };
        auto eraseOne = [&](long long x) {
            auto it = freq.find(x);
            if (it != freq.end() && it->second > 0) {
                it->second--;
            }
        };
        vector<long long> A;
        A.reserve((size_t)N);
        long long A1 = S[0] / K;
        A.push_back(A1);
        eraseOne((long long)((__int128)K * A1));
        for (long long idx = 1; idx < N; idx++) {
            long long curMin = getMin();
            long long Ai = (long long)((__int128)curMin - (__int128)(K - 1) * A[0]);
            A.push_back(Ai);
            function<void(int, long long, __int128)> gen = [&](int pos, long long rem, __int128 curSum) {
                if (rem == 0) {
                    eraseOne((long long)curSum);
                    return;
                }
                if (pos == (int)idx) {
                    eraseOne((long long)(curSum + (__int128)rem * A[pos]));
                    return;
                }
                for (long long cnt = 0; cnt <= rem; cnt++) {
                    gen(pos + 1, rem - cnt, curSum + (__int128)cnt * A[pos]);
                }
            };
            gen(0, K - 1, (__int128)Ai);
        }
        for (long long i = 0; i < N; i++) {
            if (i > 0) {
                out += ' ';
            }
            out += to_string(A[(size_t)i]);
        }
        out += '\n';
    }
    cout << out;
    return 0;
}
