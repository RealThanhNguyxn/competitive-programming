#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'travelAroundTheWorld' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY a
 *  2. INTEGER_ARRAY b
 *  3. LONG_INTEGER c
 */

int travelAroundTheWorld(vector<int> a, vector<int> b, long c) {
    const long long INF = (long long)4e18;
    long long cap = (long long)c;
    int n = (int)a.size();
    struct Node {
        long long need;
        long long delta;
        long long capOut;
    };
    auto compose = [&](const Node &x, const Node &y) -> Node {
        Node r;
        r.delta = x.delta + y.delta;
        r.capOut = min(x.capOut + y.delta, y.capOut);
        if (x.need >= INF / 2 || y.need >= INF / 2 || x.capOut < y.need) {
            r.need = INF;
        } else {
            r.need = max(x.need, y.need - x.delta);
        }
        return r;
    };
    int size = 1;
    while (size < 2 * n) {
        size *= 2;
    }
    Node identity;
    identity.need = -INF;
    identity.delta = 0;
    identity.capOut = INF;
    vector<Node> seg(2 * size, identity);
    for (int i = 0; i < 2 * n; i++) {
        int idx = i % n;
        Node nd;
        nd.delta = (long long)a[idx] - (long long)b[idx];
        nd.capOut = cap - (long long)b[idx];
        if ((long long)b[idx] > cap) {
            nd.need = INF;
        } else {
            nd.need = (long long)b[idx] - (long long)a[idx];
        }
        seg[size + i] = nd;
    }
    for (int i = size - 1; i >= 1; i--) {
        seg[i] = compose(seg[2 * i], seg[2 * i + 1]);
    }
    int answer = 0;
    for (int s = 0; s < n; s++) {
        int l = s + size;
        int r = s + n + size;
        Node left = identity;
        Node right = identity;
        while (l < r) {
            if (l % 2 == 1) {
                left = compose(left, seg[l]);
                l++;
            }
            if (r % 2 == 1) {
                r--;
                right = compose(seg[r], right);
            }
            l /= 2;
            r /= 2;
        }
        Node whole = compose(left, right);
        if (whole.need <= 0) {
            answer++;
        }
    }
    return answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string nc_temp;
    getline(cin, nc_temp);

    vector<string> nc = split(rtrim(nc_temp));

    int n = stoi(nc[0]);

    long c = stol(nc[1]);

    string a_temp_temp;
    getline(cin, a_temp_temp);

    vector<string> a_temp = split(rtrim(a_temp_temp));

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        int a_item = stoi(a_temp[i]);

        a[i] = a_item;
    }

    string b_temp_temp;
    getline(cin, b_temp_temp);

    vector<string> b_temp = split(rtrim(b_temp_temp));

    vector<int> b(n);

    for (int i = 0; i < n; i++) {
        int b_item = stoi(b_temp[i]);

        b[i] = b_item;
    }

    int result = travelAroundTheWorld(a, b, c);

    fout << result << "\n";

    fout.close();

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
