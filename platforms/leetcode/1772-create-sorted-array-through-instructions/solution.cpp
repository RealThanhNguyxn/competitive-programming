class Solution {
public:
    static const int m = 1e9 + 7;
    static const int mv = 100000;

    vector<int> b;

    void update(int i, int v) {
        while (i <= mv) {
            b[i] += v;
            i += i & (-i);
        }
    }

    int query(int i) {
        int s = 0;
        while (i > 0) {
            s += b[i];
            i -= i & (-i);
        }
        return s;
    }
    
    int createSortedArray(vector<int>& instructions) {
        b.assign(mv + 1, 0);

        long long sum = 0;
        int total = 0;

        for (int n : instructions) {
            int s = query(n - 1);
            int g = total - query(n);

            sum = (sum + min(s, g)) % m;

            update(n, 1);
            total++;
        }
        return (int)sum;
    }
};
