#include <bits/stdc++.h>
using namespace std;

template <class T>
static inline bool umax(T &a, const T &b){ if(a < b){ a = b; return true; } return false; }

static const long long NEG_INF = (long long)-4e18;
static const int LG = 61;

static long long get_different(long long power, long long k, long long A){
    long long B = k - A;
    vector<vector<long long>> dp(2, vector<long long>(16, NEG_INF));
    dp[0][0] = 0;

    for(int L = LG - 1; L >= 0; --L){
        vector<vector<long long>> ndp(2, vector<long long>(16, NEG_INF));
        for(int C = 0; C < 2; ++C){
            for(int cd = 0; cd < 4; ++cd){
                int a = (A >> L) & 1;
                int b = (B >> L) & 1;
                int c = (cd >> 1) & 1;
                int d = cd & 1;

                int newC = ((k >> L) & 1) ^ c ^ d;
                if(((newC + c + d) >= 2) != C) continue;

                for(int mask = 0; mask < 16; ++mask){
                    long long cur = dp[C][mask];
                    if(cur < 0) continue;

                    int nm = mask;
                    long long add = 0;

                    if(((1LL << L) >= power) && c){
                        add += (2LL << L) - 2;
                        nm |= (1 << 0) | (1 << 2);
                    }
                    if(((1LL << L) >= power) && d){
                        add += (2LL << L) - 2;
                        nm |= (1 << 1) | (1 << 3);
                    }

                    if((((nm >> 0) & 1) ^ 1) && (a & c)){
                        add += (1LL << (L + 1)) - 1;
                        nm |= 1 << 0;
                    }
                    if((((nm >> 1) & 1) ^ 1) && (a & d)){
                        add += (1LL << (L + 1)) - 1;
                        nm |= 1 << 1;
                    }
                    if((((nm >> 2) & 1) ^ 1) && (b & c)){
                        add += (1LL << (L + 1)) - 1;
                        nm |= 1 << 2;
                    }
                    if((((nm >> 3) & 1) ^ 1) && (b & d)){
                        add += (1LL << (L + 1)) - 1;
                        nm |= 1 << 3;
                    }

                    if((((nm >> 0) & 1) ^ 1)) add += (long long)(a | c) << L;
                    if((((nm >> 1) & 1) ^ 1)) add += (long long)(a | d) << L;
                    if((((nm >> 2) & 1) ^ 1)) add += (long long)(b | c) << L;
                    if((((nm >> 3) & 1) ^ 1)) add += (long long)(b | d) << L;

                    umax(ndp[newC][nm], cur + add);
                }
            }
        }
        dp.swap(ndp);
    }

    long long best = NEG_INF;
    for(int mask = 0; mask < 16; ++mask) umax(best, dp[0][mask]);
    return best + 4;
}

static long long solve_one(long long x, long long k){
    if(k == 1) return 1;
    long long r = x + k - 1;
    int px = 63 - __builtin_clzll((unsigned long long)(x ^ r));
    long long Px = 1LL << px;

    x &= (2 * Px - 1);
    long long a = (Px - 1) - x;

    return get_different(Px, k - 2, a);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T; 
    cin >> T;
    while(T--){
        long long x, k;
        cin >> x >> k;
        cout << solve_one(x, k) << '\n';
    }
    return 0;
}
