#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'similarPair' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER k
 *  3. 2D_INTEGER_ARRAY edges
 */

long similarPair(int n, int k, vector<vector<int>> edges) {
    vector<vector<int>> children(n + 1);
    vector<int> isChild(n + 1, 0);
    for (size_t i = 0; i < edges.size(); i++) {
        int p = edges[i][0];
        int c = edges[i][1];
        children[p].push_back(c);
        isChild[c] = 1;
    }
    vector<int> bit(n + 2, 0);
    auto bitAdd = [&](int idx, int delta) {
        for (; idx <= n; idx += idx & -idx) {
            bit[idx] += delta;
        }
    };
    auto bitSum = [&](int idx) {
        int s = 0;
        for (; idx > 0; idx -= idx & -idx) {
            s += bit[idx];
        }
        return s;
    };
    long long ans = 0;
    vector<pair<int, int>> stack;
    for (int v = 1; v <= n; v++) {
        if (!isChild[v]) {
            stack.push_back(make_pair(v, 0));
        }
    }
    while (!stack.empty()) {
        pair<int, int> cur = stack.back();
        stack.pop_back();
        int v = cur.first;
        int state = cur.second;
        if (state == 0) {
            int lo = v - k;
            if (lo < 1) {
                lo = 1;
            }
            int hi = v + k;
            if (hi > n) {
                hi = n;
            }
            ans += bitSum(hi) - bitSum(lo - 1);
            bitAdd(v, 1);
            stack.push_back(make_pair(v, 1));
            for (size_t i = 0; i < children[v].size(); i++) {
                stack.push_back(make_pair(children[v][i], 0));
            }
        } else {
            bitAdd(v, -1);
        }
    }
    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    vector<vector<int>> edges(n - 1);

    for (int i = 0; i < n - 1; i++) {
        edges[i].resize(2);

        string edges_row_temp_temp;
        getline(cin, edges_row_temp_temp);

        vector<string> edges_row_temp = split(rtrim(edges_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int edges_row_item = stoi(edges_row_temp[j]);

            edges[i][j] = edges_row_item;
        }
    }

    long result = similarPair(n, k, edges);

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
