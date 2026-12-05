#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'changeBits' function below.
 *
 * The function accepts following parameters:
 *  1. STRING a
 *  2. STRING b
 *  3. STRING_ARRAY queries
 */

void changeBits(string a, string b, vector<string> queries) {
    int n = (int)a.size();
    int N = n + 1;
    vector<int> abit(N, 0);
    vector<int> bbit(N, 0);
    for (int i = 0; i < n; i++) {
        abit[i] = a[n - 1 - i] - '0';
        bbit[i] = b[n - 1 - i] - '0';
    }
    struct Node {
        int f[2];
    };
    auto composeNode = [](const Node &left, const Node &right) {
        Node res;
        res.f[0] = right.f[left.f[0]];
        res.f[1] = right.f[left.f[1]];
        return res;
    };
    int SZ = 1;
    while (SZ < N) {
        SZ <<= 1;
    }
    vector<Node> seg(2 * SZ);
    for (int i = 0; i < SZ; i++) {
        int sum = 0;
        if (i < N) {
            sum = abit[i] + bbit[i];
        }
        seg[SZ + i].f[0] = (sum >= 2 ? 1 : 0);
        seg[SZ + i].f[1] = (sum + 1 >= 2 ? 1 : 0);
    }
    for (int i = SZ - 1; i >= 1; i--) {
        seg[i] = composeNode(seg[i << 1], seg[i << 1 | 1]);
    }
    auto pointUpdate = [&](int pos) {
        int sum = abit[pos] + bbit[pos];
        int p = SZ + pos;
        seg[p].f[0] = (sum >= 2 ? 1 : 0);
        seg[p].f[1] = (sum + 1 >= 2 ? 1 : 0);
        p >>= 1;
        while (p >= 1) {
            seg[p] = composeNode(seg[p << 1], seg[p << 1 | 1]);
            if (p == 1) {
                break;
            }
            p >>= 1;
        }
    };
    auto rangeQuery = [&](int l, int r) {
        Node leftRes;
        leftRes.f[0] = 0;
        leftRes.f[1] = 1;
        Node rightRes;
        rightRes.f[0] = 0;
        rightRes.f[1] = 1;
        int L = l + SZ;
        int R = r + SZ;
        while (L < R) {
            if (L & 1) {
                leftRes = composeNode(leftRes, seg[L]);
                L++;
            }
            if (R & 1) {
                R--;
                rightRes = composeNode(seg[R], rightRes);
            }
            L >>= 1;
            R >>= 1;
        }
        return composeNode(leftRes, rightRes);
    };
    string ans;
    ans.reserve(queries.size());
    for (int qi = 0; qi < (int)queries.size(); qi++) {
        stringstream ss(queries[qi]);
        string cmd;
        ss >> cmd;
        if (cmd == "set_a") {
            int idx = 0;
            int x = 0;
            ss >> idx >> x;
            if (idx >= 0 && idx < N) {
                abit[idx] = x;
                pointUpdate(idx);
            }
        } else if (cmd == "set_b") {
            int idx = 0;
            int x = 0;
            ss >> idx >> x;
            if (idx >= 0 && idx < N) {
                bbit[idx] = x;
                pointUpdate(idx);
            }
        } else if (cmd == "get_c") {
            int idx = 0;
            ss >> idx;
            int bit = 0;
            if (idx >= 0 && idx <= n) {
                int carry = 0;
                if (idx > 0) {
                    Node res = rangeQuery(0, idx);
                    carry = res.f[0];
                }
                int sum = abit[idx] + bbit[idx] + carry;
                bit = sum % 2;
            } else {
                bit = 0;
            }
            ans.push_back(char('0' + bit));
        }
    }
    cout << ans << "\n";
}
int main()
{
    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int ab_size = stoi(first_multiple_input[0]);

    int queries_size = stoi(first_multiple_input[1]);

    string a;
    getline(cin, a);

    string b;
    getline(cin, b);

    vector<string> queries(queries_size);

    for (int i = 0; i < queries_size; i++) {
        string queries_item;
        getline(cin, queries_item);

        queries[i] = queries_item;
    }

    changeBits(a, b, queries);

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
