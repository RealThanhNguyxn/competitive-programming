#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <iostream>

using namespace std;

const int MOD = 1000000007;
int inv[105];

// 1. Tính toán mọi thứ ở Compile-time / Pre-runtime
int init = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    inv[1] = 1;
    for (int i = 2; i <= 100; i++) {
        long long a = i, b = MOD - 2, r = 1;
        while (b) {
            if (b & 1) r = (r * a) % MOD;
            a = (a * a) % MOD;
            b >>= 1;
        }
        inv[i] = r;
    }
    return 0;
}();

// 2. Mảng thô toàn cục (Giữ cho Memory siêu thấp và Cache Hit Rate cao nhất)
int seq_global[100005];

class Fancy {
    int sz;
    // 3. Trở về long long chuẩn để CPU xử lý phép % nhanh nhất với số có dấu
    long long mul;
    long long add;
    long long inv_mul;

public:
    Fancy() {
        sz = 0; // Tái sử dụng mảng global tốn 0ms
        mul = 1;
        add = 0;
        inv_mul = 1;
    }

    void append(int val) {
        long long x = val - add;
        if (x < 0) x += MOD; // Xử lý số âm an toàn và cực nhanh bằng phép cộng
        seq_global[sz++] = (x * inv_mul) % MOD;
    }

    void addAll(int inc) {
        add += inc;
        if (add >= MOD) add -= MOD;
    }

    void multAll(int m) {
        if (m == 1) return; // Bỏ qua test case bẫy
        mul = (mul * m) % MOD;
        add = (add * m) % MOD;
        inv_mul = (inv_mul * inv[m]) % MOD;
    }

    int getIndex(int idx) {
        if (idx >= sz) return -1;
        return (seq_global[idx] * mul + add) % MOD;
    }
};
