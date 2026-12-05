#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);



int main()
{
    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    string balls;
    getline(cin, balls);

    unsigned int startBits = 0;
    for (int i = 0; i < n; i++) {
        if (balls[i] == 'W') {
            startBits |= (1u << i);
        }
    }
    int targetLen = n - k;
    struct Solver {
        int targetLen;
        struct Entry {
            unsigned int key;
            double val;
        };
        vector<Entry> table;
        int hmask;
        Solver(int tl) : targetLen(tl) {
            int sz = 1 << 22;
            table.assign(sz, {0, 0.0});
            hmask = sz - 1;
        }
        unsigned int canon(unsigned int key) {
            int L = 31 - __builtin_clz(key);
            if (L == 0) {
                return key;
            }
            unsigned int bits = key ^ (1u << L);
            unsigned int r = bits;
            r = ((r & 0x55555555u) << 1) | ((r >> 1) & 0x55555555u);
            r = ((r & 0x33333333u) << 2) | ((r >> 2) & 0x33333333u);
            r = ((r & 0x0F0F0F0Fu) << 4) | ((r >> 4) & 0x0F0F0F0Fu);
            r = ((r & 0x00FF00FFu) << 8) | ((r >> 8) & 0x00FF00FFu);
            r = (r << 16) | (r >> 16);
            r >>= (32 - L);
            unsigned int rkey = (1u << L) | r;
            return key < rkey ? key : rkey;
        }
        double solve(unsigned int key) {
            key = canon(key);
            unsigned int h = (key * 2654435761u) >> 10;
            int slot = (int)(h & (unsigned int)hmask);
            while (table[slot].key != 0 && table[slot].key != key) {
                slot = (slot + 1) & hmask;
            }
            if (table[slot].key == key) {
                return table[slot].val;
            }
            int L = 31 - __builtin_clz(key);
            unsigned int bits = key ^ (1u << L);
            double res;
            if (L == targetLen) {
                res = 0.0;
            } else if (targetLen == 0) {
                res = (double)__builtin_popcount(bits);
            } else if (bits == 0) {
                res = 0.0;
            } else if (bits == (1u << L) - 1) {
                res = (double)(L - targetLen);
            } else {
                double vals[30];
                for (int p = 0; p < L; p++) {
                    unsigned int nb = (bits & ((1u << p) - 1)) | ((bits >> (p + 1)) << p);
                    unsigned int ckey = (1u << (L - 1)) | nb;
                    vals[p] = ((bits >> p) & 1u ? 1.0 : 0.0) + solve(ckey);
                }
                double sum = 0.0;
                for (int x = 1; x <= L; x++) {
                    double a = vals[x - 1];
                    double b = vals[L - x];
                    sum += (a > b ? a : b);
                }
                res = sum / L;
            }
            slot = (int)(h & (unsigned int)hmask);
            while (table[slot].key != 0) {
                slot = (slot + 1) & hmask;
            }
            table[slot].key = key;
            table[slot].val = res;
            return res;
        }
    };
    Solver solver(targetLen);
    unsigned int startKey = (1u << n) | startBits;
    double ans = solver.solve(startKey);
    cout << fixed << setprecision(10) << ans << "\n";

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
        s.end()
    );

    return s;
}

vector<string> split(const string &str) {
    vector<string> tokens;

    string::size_type start = 0;
    string::size_type end = 0;

    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));

        start = end + 1;
    }

    tokens.push_back(str.substr(start));

    return tokens;
}
