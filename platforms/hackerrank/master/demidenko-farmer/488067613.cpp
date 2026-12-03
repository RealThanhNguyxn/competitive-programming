#include <bits/stdc++.h>
using namespace std;

// Fast input scanner.
struct FastScanner {
    static const int BUFFER_SIZE = 1 << 20;
    char buffer[BUFFER_SIZE];
    int index, size;
    FastScanner() : index(0), size(0) {}
    inline char next_char() {
        if (index >= size) {
            size = fread(buffer, 1, BUFFER_SIZE, stdin);
            index = 0;
            if (size == 0) return 0;
        }
        return buffer[index++];
    }
    bool next_int(int &out) {
        char c;
        int sign = 1;
        int value = 0;
        c = next_char();
        if (!c) return false;
        while (c != '-' && (c < '0' || c > '9')) {
            c = next_char();
            if (!c) return false;
        }
        if (c == '-') {
            sign = -1;
            c = next_char();
        }
        for (; c >= '0' && c <= '9'; c = next_char()) value = value * 10 + (c - '0');
        out = value * sign;
        return true;
    }
    // Next '0' or '1' character, skipping everything else.
    int next_bit() {
        char c = next_char();
        while (c != '0' && c != '1') c = next_char();
        return c - '0';
    }
};

int main() {
    FastScanner scanner;
    int N, M;
    if (!scanner.next_int(N)) return 0;
    scanner.next_int(M);

    int words = (M + 63) / 64;
    vector<vector<unsigned long long>> rows(N, vector<unsigned long long>(words, 0ULL));
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < M; ++c) {
            if (scanner.next_bit()) rows[r][c >> 6] |= 1ULL << (c & 63);
        }
    }
    unsigned long long last_mask = (M % 64 == 0) ? ~0ULL : ((1ULL << (M % 64)) - 1ULL);

    // For a run of L ones at height h, widths j = 1..L gain (L + 1 - j).
    vector<vector<long long>> diff_const(N + 2, vector<long long>(M + 3, 0));
    vector<vector<long long>> diff_slope(N + 2, vector<long long>(M + 3, 0));

    vector<unsigned long long> current(words);
    for (int top = 0; top < N; ++top) {
        for (int w = 0; w < words; ++w) current[w] = ~0ULL;
        current[words - 1] = last_mask;
        for (int bottom = top; bottom < N; ++bottom) {
            bool any = false;
            for (int w = 0; w < words; ++w) {
                current[w] &= rows[bottom][w];
                if (current[w]) any = true;
            }
            if (!any) break;
            int height = bottom - top + 1;
            long long *dc = diff_const[height].data();
            long long *ds = diff_slope[height].data();
            long long run = 0;
            for (int w = 0; w < words; ++w) {
                unsigned long long word = current[w];
                if (word == ~0ULL) {
                    run += 64;
                    continue;
                }
                int lead = __builtin_ctzll(~word);
                run += lead;
                if (run > 0) {
                    dc[1] += run + 1;
                    dc[run + 1] -= run + 1;
                    ds[1] += 1;
                    ds[run + 1] -= 1;
                    run = 0;
                }
                word >>= lead;
                int remaining = 64 - lead;
                while (word) {
                    int zeros = __builtin_ctzll(word);
                    word >>= zeros;
                    remaining -= zeros;
                    if (!word) break;
                    int ones = __builtin_ctzll(~word);
                    if (ones >= remaining) {
                        run = ones;
                        word = 0;
                        break;
                    }
                    dc[1] += ones + 1;
                    dc[ones + 1] -= ones + 1;
                    ds[1] += 1;
                    ds[ones + 1] -= 1;
                    word >>= ones;
                    remaining -= ones;
                }
            }
            if (run > 0) {
                dc[1] += run + 1;
                dc[run + 1] -= run + 1;
                ds[1] += 1;
                ds[run + 1] -= 1;
            }
        }
    }

    string output;
    output.reserve((size_t)N * M * 4);
    char number_buffer[32];
    for (int h = 1; h <= N; ++h) {
        long long pref_const = 0, pref_slope = 0;
        for (int j = 1; j <= M; ++j) {
            pref_const += diff_const[h][j];
            pref_slope += diff_slope[h][j];
            long long value = pref_const - (long long)j * pref_slope;
            int len = snprintf(number_buffer, sizeof(number_buffer), "%lld", value);
            output.append(number_buffer, len);
            output.push_back(j == M ? '\n' : ' ');
        }
    }
    fwrite(output.data(), 1, output.size(), stdout);
    return 0;
}
