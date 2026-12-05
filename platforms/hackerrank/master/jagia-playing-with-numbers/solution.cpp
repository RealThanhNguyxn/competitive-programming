#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */
    const int N = 1000000;
    const int BLOCK = 1024;
    static long long bucketArr[1000001];
    static long long blockSum[1000];
    auto pointAdd = [&](int p, long long delta) {
        bucketArr[p] += delta;
        blockSum[(p - 1) / BLOCK] += delta;
    };
    auto rangeSum = [&](int l, int r) {
        long long res = 0;
        int bl = (l - 1) / BLOCK;
        int br = (r - 1) / BLOCK;
        if (bl == br) {
            for (int i = l; i <= r; ++i) {
                res += bucketArr[i];
            }
            return res;
        }
        int endBl = (bl + 1) * BLOCK;
        for (int i = l; i <= endBl; ++i) {
            res += bucketArr[i];
        }
        for (int b = bl + 1; b <= br - 1; ++b) {
            res += blockSum[b];
        }
        int startBr = br * BLOCK + 1;
        for (int i = startBr; i <= r; ++i) {
            res += bucketArr[i];
        }
        return res;
    };
    auto buildChain = [&](int p) {
        vector<int> chain;
        chain.push_back(p);
        int prev = p;
        for (int k = 1; k <= 30; ++k) {
            long long pow2 = 1LL << k;
            long long f = ((long long)p + pow2 - 1) / pow2 * pow2;
            if (f > N) {
                break;
            }
            if (f != prev) {
                chain.push_back((int)f);
                prev = (int)f;
            }
        }
        return chain;
    };
    int fixedVals[4] = {64, 448, 15808, 48576};
    vector<int> fixedChains[4];
    for (int i = 0; i < 4; ++i) {
        fixedChains[i] = buildChain(fixedVals[i]);
    }
    vector<int> fixedChain = fixedChains[3];
    long long fixedTotal = 0;
    int Q;
    if (scanf("%d", &Q) != 1) {
        return 0;
    }
    for (int qi = 0; qi < Q; ++qi) {
        char type;
        scanf(" %c", &type);
        if (type == 'U') {
            int pos;
            long long M;
            int plus;
            scanf("%d %lld %d", &pos, &M, &plus);
            fixedTotal += 49900LL * M;
            int cntG[4] = {0, 0, 0, 0};
            int s = pos;
            for (int i = 0; i < 50; ++i) {
                pointAdd(s, M);
                int prev = s;
                int gval = -1;
                for (int k = 1; k <= 30; ++k) {
                    long long pow2 = 1LL << k;
                    long long f = ((long long)s + pow2 - 1) / pow2 * pow2;
                    if (f > N) {
                        gval = (int)(f - N);
                        break;
                    }
                    if (f != prev) {
                        pointAdd((int)f, M);
                        prev = (int)f;
                    }
                }
                int gidx = -1;
                for (int t = 0; t < 4; ++t) {
                    if (fixedVals[t] == gval) {
                        gidx = t;
                        break;
                    }
                }
                if (gidx >= 0) {
                    cntG[gidx]++;
                } else {
                    vector<int> ch = buildChain(gval);
                    for (size_t t = 0; t < ch.size(); ++t) {
                        pointAdd(ch[t], M);
                    }
                }
                s = s + plus;
                if (s > N) {
                    s -= N;
                }
            }
            for (int t = 0; t < 4; ++t) {
                if (cntG[t] > 0) {
                    long long delta = M * cntG[t];
                    for (size_t u = 0; u < fixedChains[t].size(); ++u) {
                        pointAdd(fixedChains[t][u], delta);
                    }
                }
            }
        } else {
            int l;
            int r;
            scanf("%d %d", &l, &r);
            long long ans = rangeSum(l, r);
            int cntFixed = 0;
            for (size_t t = 0; t < fixedChain.size(); ++t) {
                if (fixedChain[t] >= l && fixedChain[t] <= r) {
                    ++cntFixed;
                }
            }
            ans += fixedTotal * cntFixed;
            printf("%lld\n", ans);
        }
    }    return 0;
}
