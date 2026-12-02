#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <string>
#include <cstdint>
using namespace std;


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) {
        return 0;
    }
    string initStr;
    cin >> initStr;
    int W = (N + 63) / 64;
    vector<unsigned long long> bits(W, 0ULL);
    for (int i = 0; i < N && i < (int)initStr.size(); i++) {
        if (initStr[i] == 'b') {
            bits[i >> 6] |= (1ULL << (i & 63));
        }
    }
    auto getBit = [&](int pos) -> int {
        return (int)((bits[pos >> 6] >> (pos & 63)) & 1ULL);
    };
    auto extractSeg = [&](int l, int len, vector<unsigned long long> &out) {
        int ws = (len + 63) / 64;
        out.assign(ws, 0ULL);
        for (int w = 0; w < ws; w++) {
            int pos = l + w * 64;
            int idx = pos >> 6;
            int off = pos & 63;
            unsigned long long val = bits[idx] >> off;
            if (off && idx + 1 < W) {
                val |= bits[idx + 1] << (64 - off);
            }
            out[w] = val;
        }
        if (len % 64 != 0 && ws > 0) {
            out[ws - 1] &= ((1ULL << (len % 64)) - 1ULL);
        }
    };
    auto insertSeg = [&](int l, int len, const vector<unsigned long long> &seg) {
        int ws = (len + 63) / 64;
        for (int w = 0; w < ws; w++) {
            int chunkLen = min(64, len - w * 64);
            unsigned long long maskChunk = (chunkLen == 64 ? ~0ULL : ((1ULL << chunkLen) - 1ULL));
            unsigned long long val = seg[w] & maskChunk;
            int pos = l + w * 64;
            int idx = pos >> 6;
            int off = pos & 63;
            bits[idx] &= ~(maskChunk << off);
            bits[idx] |= (val << off);
            if (off + chunkLen > 64 && idx + 1 < W) {
                int highBits = off + chunkLen - 64;
                unsigned long long maskHigh = (highBits == 64 ? ~0ULL : ((1ULL << highBits) - 1ULL));
                bits[idx + 1] &= ~maskHigh;
                bits[idx + 1] |= (val >> (64 - off)) & maskHigh;
            }
        }
    };
    auto reverse64 = [&](unsigned long long x) -> unsigned long long {
        x = ((x & 0x5555555555555555ULL) << 1) | ((x >> 1) & 0x5555555555555555ULL);
        x = ((x & 0x3333333333333333ULL) << 2) | ((x >> 2) & 0x3333333333333333ULL);
        x = ((x & 0x0F0F0F0F0F0F0F0FULL) << 4) | ((x >> 4) & 0x0F0F0F0F0F0F0F0FULL);
        x = ((x & 0x00FF00FF00FF00FFULL) << 8) | ((x >> 8) & 0x00FF00FF00FF00FFULL);
        x = ((x & 0x0000FFFF0000FFFFULL) << 16) | ((x >> 16) & 0x0000FFFF0000FFFFULL);
        x = (x << 32) | (x >> 32);
        return x;
    };
    int Mq;
    cin >> Mq;
    string outStr;
    outStr.reserve(1024);
    vector<unsigned long long> segA;
    vector<unsigned long long> segB;
    vector<unsigned long long> segM;
    for (int qi = 0; qi < Mq; qi++) {
        char type;
        cin >> type;
        if (type == 'C') {
            int l, r;
            char ch;
            cin >> l >> r >> ch;
            l--;
            r--;
            int val = (ch == 'b' ? 1 : 0);
            int wl = l >> 6;
            int wr = r >> 6;
            for (int w = wl; w <= wr; w++) {
                unsigned long long mask = ~0ULL;
                if (w == wl) {
                    mask &= (~0ULL << (l & 63));
                }
                if (w == wr && ((r & 63) != 63)) {
                    mask &= ((1ULL << ((r & 63) + 1)) - 1ULL);
                }
                if (val) {
                    bits[w] |= mask;
                } else {
                    bits[w] &= ~mask;
                }
            }
        } else if (type == 'R') {
            int l, r;
            cin >> l >> r;
            l--;
            r--;
            int len = r - l + 1;
            extractSeg(l, len, segA);
            int ws = (len + 63) / 64;
            vector<unsigned long long> rev(ws, 0ULL);
            for (int w = 0; w < ws; w++) {
                rev[w] = reverse64(segA[ws - 1 - w]);
            }
            int excess = ws * 64 - len;
            if (excess > 0) {
                for (int w = 0; w < ws; w++) {
                    unsigned long long low = rev[w] >> excess;
                    unsigned long long high = 0ULL;
                    if (w + 1 < ws) {
                        high = rev[w + 1] << (64 - excess);
                    }
                    rev[w] = low | high;
                }
            }
            insertSeg(l, len, rev);
        } else if (type == 'S') {
            int l1, r1, l2, r2;
            cin >> l1 >> r1 >> l2 >> r2;
            l1--;
            r1--;
            l2--;
            r2--;
            int lenA = r1 - l1 + 1;
            int lenB = r2 - l2 + 1;
            int lenM = l2 - r1 - 1;
            extractSeg(l1, lenA, segA);
            extractSeg(l2, lenB, segB);
            if (lenM > 0) {
                extractSeg(r1 + 1, lenM, segM);
            }
            insertSeg(l1, lenB, segB);
            if (lenM > 0) {
                insertSeg(l1 + lenB, lenM, segM);
            }
            insertSeg(l1 + lenB + lenM, lenA, segA);
        } else if (type == 'W') {
            int l, r;
            cin >> l >> r;
            l--;
            r--;
            for (int i = l; i <= r; i++) {
                outStr.push_back(getBit(i) ? 'b' : 'a');
            }
            outStr.push_back('\n');
        } else if (type == 'H') {
            int l1, l2, len;
            cin >> l1 >> l2 >> len;
            l1--;
            l2--;
            extractSeg(l1, len, segA);
            extractSeg(l2, len, segB);
            long long dist = 0;
            for (size_t w = 0; w < segA.size(); w++) {
                dist += __builtin_popcountll(segA[w] ^ segB[w]);
            }
            outStr += to_string(dist);
            outStr.push_back('\n');
        }
    }
    cout << outStr;    return 0;
}
