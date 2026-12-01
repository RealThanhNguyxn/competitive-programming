#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'valueOfFriendsship' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY friendships
 */

long valueOfFriendsship(int n, vector<vector<int>> friendships) {
    vector<int> parent(n + 1);
    vector<int> compSize(n + 1, 1);
    for (int i = 0; i <= n; i++) {
        parent[i] = i;
    }
    auto findRoot = [&](int x) {
        int root = x;
        while (parent[root] != root) {
            root = parent[root];
        }
        while (parent[x] != root) {
            int nxt = parent[x];
            parent[x] = root;
            x = nxt;
        }
        return root;
    };
    for (size_t i = 0; i < friendships.size(); i++) {
        int a = findRoot(friendships[i][0]);
        int b = findRoot(friendships[i][1]);
        if (a != b) {
            if (compSize[a] > compSize[b]) {
                swap(a, b);
            }
            parent[a] = b;
            compSize[b] += compSize[a];
        }
    }
    vector<int> sizes;
    for (int i = 1; i <= n; i++) {
        if (parent[i] == i) {
            sizes.push_back(compSize[i]);
        }
    }
    sort(sizes.begin(), sizes.end(), greater<int>());
    long long total = 0;
    long long current = 0;
    long long merges = 0;
    for (size_t c = 0; c < sizes.size(); c++) {
        long long s = sizes[c];
        for (long long j = 1; j < s; j++) {
            current += 2 * j;
            total += current;
            merges++;
        }
    }
    long long extra = (long long)friendships.size() - merges;
    total += extra * current;
    return (long)total;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int n = stoi(first_multiple_input[0]);

        int m = stoi(first_multiple_input[1]);

        vector<vector<int>> friendships(m);

        for (int i = 0; i < m; i++) {
            friendships[i].resize(2);

            string friendships_row_temp_temp;
            getline(cin, friendships_row_temp_temp);

            vector<string> friendships_row_temp = split(rtrim(friendships_row_temp_temp));

            for (int j = 0; j < 2; j++) {
                int friendships_row_item = stoi(friendships_row_temp[j]);

                friendships[i][j] = friendships_row_item;
            }
        }

        long result = valueOfFriendsship(n, friendships);

        fout << result << "\n";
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
