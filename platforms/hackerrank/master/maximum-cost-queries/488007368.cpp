#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
*
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. 2D_INTEGER_ARRAY tree
 *  2. 2D_INTEGER_ARRAY queries
 */
vector<long long> solve(vector<vector<int>> tree, vector<vector<int>> queries) {
    int n = tree.size() + 1;
    vector<vector<int>> edges = tree;
    sort(edges.begin(), edges.end(), [](const vector<int> &a, const vector<int> &b) {
        return a[2] < b[2];
    });
    vector<int> parent(n + 1);
    vector<long long> sz(n + 1, 1);
    for (int i = 0; i <= n; i++) {
        parent[i] = i;
    }
    function<int(int)> findRoot = [&](int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    };
    vector<int> weights;
    vector<long long> prefix;
    long long total = 0;
    int i = 0;
    while (i < (int)edges.size()) {
        int w = edges[i][2];
        while (i < (int)edges.size() && edges[i][2] == w) {
            int ru = findRoot(edges[i][0]);
            int rv = findRoot(edges[i][1]);
            if (ru != rv) {
                total += sz[ru] * sz[rv];
                if (sz[ru] < sz[rv]) {
                    swap(ru, rv);
                }
                parent[rv] = ru;
                sz[ru] += sz[rv];
            }
            i++;
        }
        weights.push_back(w);
        prefix.push_back(total);
    }
    vector<long long> ans;
    for (int qi = 0; qi < (int)queries.size(); qi++) {
        int left = queries[qi][0];
        int right = queries[qi][1];
        int hi = upper_bound(weights.begin(), weights.end(), right) - weights.begin() - 1;
        int lo = lower_bound(weights.begin(), weights.end(), left) - weights.begin() - 1;
        long long hiVal = 0;
        long long loVal = 0;
        if (hi >= 0) {
            hiVal = prefix[hi];
        }
        if (lo >= 0) {
            loVal = prefix[lo];
        }
        ans.push_back(hiVal - loVal);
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

    int q = stoi(first_multiple_input[1]);

    vector<vector<int>> tree(n - 1);

    for (int i = 0; i < n - 1; i++) {
        tree[i].resize(3);

        string tree_row_temp_temp;
        getline(cin, tree_row_temp_temp);

        vector<string> tree_row_temp = split(rtrim(tree_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int tree_row_item = stoi(tree_row_temp[j]);

            tree[i][j] = tree_row_item;
        }
    }

    vector<vector<int>> queries(q);

    for (int i = 0; i < q; i++) {
        queries[i].resize(2);

        string queries_row_temp_temp;
        getline(cin, queries_row_temp_temp);

        vector<string> queries_row_temp = split(rtrim(queries_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int queries_row_item = stoi(queries_row_temp[j]);

            queries[i][j] = queries_row_item;
        }
    }
vector<long long> result = solve(tree, queries);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << "\n";
        }
    }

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
