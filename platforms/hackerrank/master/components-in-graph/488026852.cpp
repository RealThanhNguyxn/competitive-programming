#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'componentsInGraph' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts 2D_INTEGER_ARRAY gb as parameter.
 */

vector<int> componentsInGraph(vector<vector<int>> gb) {
    int maxNode = 0;
    for (size_t i = 0; i < gb.size(); ++i) {
        if (gb[i][0] > maxNode) {
            maxNode = gb[i][0];
        }
        if (gb[i][1] > maxNode) {
            maxNode = gb[i][1];
        }
    }
    vector<int> parent(maxNode + 1, 0);
    vector<int> sz(maxNode + 1, 1);
    for (int i = 0; i <= maxNode; ++i) {
        parent[i] = i;
    }
    function<int(int)> findRoot = [&](int x) {
        int r = x;
        while (parent[r] != r) {
            r = parent[r];
        }
        while (parent[x] != x) {
            int nxt = parent[x];
            parent[x] = r;
            x = nxt;
        }
        return r;
    };
    for (size_t i = 0; i < gb.size(); ++i) {
        int a = findRoot(gb[i][0]);
        int b = findRoot(gb[i][1]);
        if (a != b) {
            if (sz[a] < sz[b]) {
                swap(a, b);
            }
            parent[b] = a;
            sz[a] += sz[b];
        }
    }
    int smallest = maxNode + 1;
    int largest = 0;
    for (int i = 1; i <= maxNode; ++i) {
        if (findRoot(i) == i && sz[i] > 1) {
            if (sz[i] < smallest) {
                smallest = sz[i];
            }
            if (sz[i] > largest) {
                largest = sz[i];
            }
        }
    }
    vector<int> result;
    result.push_back(smallest);
    result.push_back(largest);
    return result;
}

int main(){
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    vector<vector<int>> gb(n);

    for (int i = 0; i < n; i++) {
        gb[i].resize(2);

        string gb_row_temp_temp;
        getline(cin, gb_row_temp_temp);

        vector<string> gb_row_temp = split(rtrim(gb_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int gb_row_item = stoi(gb_row_temp[j]);

            gb[i][j] = gb_row_item;
        }
    }

    vector<int> result = componentsInGraph(gb);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << " ";
        }
    }

    fout << "\n";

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
