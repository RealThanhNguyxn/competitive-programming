#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    int idx = 0, size = 0;
    char buf[BUFSIZE];

    inline char readChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }

    bool skipBlanks(char &c) {
        do {
            c = readChar();
            if (!c) return false;
        } while (c <= ' ');
        return true;
    }

    bool readInt(int &out) {
        char c;
        if (!skipBlanks(c)) return false;
        int sign = 1;
        if (c == '-') { sign = -1; c = readChar(); }
        long long val = 0;
        while (c > ' ') {
            val = val * 10 + (c - '0');
            c = readChar();
        }
        out = (int)(val * sign);
        return true;
    }

    bool readLongLong(long long &out) {
        char c;
        if (!skipBlanks(c)) return false;
        long long sign = 1;
        if (c == '-') { sign = -1; c = readChar(); }
        long long val = 0;
        while (c > ' ') {
            val = val * 10 + (c - '0');
            c = readChar();
        }
        out = val * sign;
        return true;
    }

    bool readToken(char &out) {
        char c;
        if (!skipBlanks(c)) return false;
        out = c;
        return true;
    }
};

struct Node {
    long long sum = 0;
    long long prefMax = 0;      // max prefix sum within segment, including empty prefix 0
    int left = 0, right = 0;
    bool hasSet = false;
    int setVal = 0;
};

static inline long long maxll(long long a, long long b) { return a > b ? a : b; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    FastScanner fs;

    int n;
    if (!fs.readInt(n)) return 0;

    vector<Node> pool;
    pool.reserve(3000000);
    pool.push_back(Node()); // index 0 = null

    auto newNode = [&]() -> int {
        pool.push_back(Node());
        return (int)pool.size() - 1;
    };

    auto applySet = [&](int v, int tl, int tr, int D) {
        long long len = (long long)tr - tl + 1;
        pool[v].sum = 1LL * D * len;
        pool[v].prefMax = maxll(0LL, 1LL * D * len);
        pool[v].hasSet = true;
        pool[v].setVal = D;
    };

    function<void(int,int,int)> push = [&](int v, int tl, int tr) {
        if (!pool[v].hasSet || tl == tr) return;
        int tm = (tl + tr) >> 1;

        if (pool[v].left == 0) pool[v].left = newNode();
        if (pool[v].right == 0) pool[v].right = newNode();

        applySet(pool[v].left, tl, tm, pool[v].setVal);
        applySet(pool[v].right, tm + 1, tr, pool[v].setVal);

        pool[v].hasSet = false;
    };

    auto getSum = [&](int v) -> long long { return v ? pool[v].sum : 0LL; };
    auto getPref = [&](int v) -> long long { return v ? pool[v].prefMax : 0LL; };

    auto pull = [&](int v) {
        int L = pool[v].left, R = pool[v].right;
        long long sumL = getSum(L), sumR = getSum(R);
        long long prefL = getPref(L), prefR = getPref(R);
        pool[v].sum = sumL + sumR;
        pool[v].prefMax = maxll(prefL, sumL + prefR);
    };

    function<int(int,int,int,int,int,int)> update =
        [&](int v, int tl, int tr, int l, int r, int D) -> int {
            if (r < tl || tr < l) return v;
            if (v == 0) v = newNode();
            if (l <= tl && tr <= r) {
                applySet(v, tl, tr, D);
                return v;
            }
            push(v, tl, tr);
            int tm = (tl + tr) >> 1;
            pool[v].left = update(pool[v].left, tl, tm, l, r, D);
            pool[v].right = update(pool[v].right, tm + 1, tr, l, r, D);
            pull(v);
            return v;
        };

    function<int(int,int,int,long long,long long)> firstOverflow =
        [&](int v, int tl, int tr, long long cur, long long h) -> int {
            if (v == 0) return -1;
            if (cur + pool[v].prefMax <= h) return -1;
            if (tl == tr) {
                // here sum is exactly d[tl]
                return (cur + pool[v].sum > h) ? tl : -1;
            }
            push(v, tl, tr);
            int tm = (tl + tr) >> 1;
            int L = pool[v].left, R = pool[v].right;

            long long prefL = getPref(L);
            if (cur + prefL > h) {
                return firstOverflow(L, tl, tm, cur, h);
            } else {
                long long sumL = getSum(L);
                return firstOverflow(R, tm + 1, tr, cur + sumL, h);
            }
        };

    int root = 0;
    string out;
    out.reserve(2000000);

    while (true) {
        char t;
        if (!fs.readToken(t)) break;
        if (t == 'E') break;
        if (t == 'I') {
            int a, b, D;
            fs.readInt(a);
            fs.readInt(b);
            fs.readInt(D);
            root = update(root, 1, n, a, b, D);
        } else if (t == 'Q') {
            long long h;
            fs.readLongLong(h);
            int pos = firstOverflow(root, 1, n, 0LL, h);
            int ans = (pos == -1) ? n : (pos - 1);
            out += to_string(ans);
            out.push_back('\n');
        }
    }

    cout << out;
    return 0;
}
