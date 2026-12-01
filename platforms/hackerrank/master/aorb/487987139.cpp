#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'aOrB' function below.
 *
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. STRING a
 *  3. STRING b
 *  4. STRING c
 */

void aOrB(int k, string a, string b, string c) {
    int len = (int)max(a.size(), max(b.size(), c.size()));
    auto pad = [&](string s) {
        return string(len - (int)s.size(), '0') + s;
    };
    string A = pad(a);
    string B = pad(b);
    string C = pad(c);
    auto hexVal = [&](char ch) {
        if (ch >= '0' && ch <= '9') {
            return ch - '0';
        }
        if (ch >= 'A' && ch <= 'F') {
            return ch - 'A' + 10;
        }
        return ch - 'a' + 10;
    };
    int bits = len * 4;
    vector<int> ba(bits, 0);
    vector<int> bb(bits, 0);
    vector<int> bc(bits, 0);
    for (int i = 0; i < len; i++) {
        int va = hexVal(A[i]);
        int vb = hexVal(B[i]);
        int vc = hexVal(C[i]);
        for (int j = 0; j < 4; j++) {
            ba[i * 4 + j] = (va >> (3 - j)) & 1;
            bb[i * 4 + j] = (vb >> (3 - j)) & 1;
            bc[i * 4 + j] = (vc >> (3 - j)) & 1;
        }
    }
    vector<int> suf(bits + 1, 0);
    for (int i = bits - 1; i >= 0; i--) {
        int mn = 0;
        if (bc[i] == 0) {
            mn = ba[i] + bb[i];
        } else if (ba[i] == 0 && bb[i] == 0) {
            mn = 1;
        }
        suf[i] = suf[i + 1] + mn;
    }
    if (suf[0] > k) {
        cout << -1 << "\n";
        return;
    }
    vector<int> ra(bits, 0);
    vector<int> rb(bits, 0);
    int budget = k;
    for (int i = 0; i < bits; i++) {
        if (bc[i] == 0) {
            ra[i] = 0;
            rb[i] = 0;
            budget -= ba[i] + bb[i];
        } else {
            int opts[3][2] = {{0, 1}, {1, 0}, {1, 1}};
            for (int t = 0; t < 3; t++) {
                int na = opts[t][0];
                int nb = opts[t][1];
                int cost = (na != ba[i]) + (nb != bb[i]);
                if (cost + suf[i + 1] <= budget) {
                    ra[i] = na;
                    rb[i] = nb;
                    budget -= cost;
                    break;
                }
            }
        }
    }
    auto toHex = [&](vector<int> &v) {
        string out;
        for (int i = 0; i < len; i++) {
            int val = 0;
            for (int j = 0; j < 4; j++) {
                val = val * 2 + v[i * 4 + j];
            }
            if (val < 10) {
                out.push_back(char('0' + val));
            } else {
                out.push_back(char('A' + val - 10));
            }
        }
        int pos = 0;
        while (pos + 1 < (int)out.size() && out[pos] == '0') {
            pos++;
        }
        return out.substr(pos);
    };
    cout << toHex(ra) << "\n";
    cout << toHex(rb) << "\n";
}

int main()
{
    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string k_temp;
        getline(cin, k_temp);

        int k = stoi(ltrim(rtrim(k_temp)));

        string a;
        getline(cin, a);

        string b;
        getline(cin, b);

        string c;
        getline(cin, c);

        aOrB(k, a, b, c);
    }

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
