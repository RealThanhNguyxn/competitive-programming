#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'storyOfATree' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY edges
 *  3. INTEGER k
 *  4. 2D_INTEGER_ARRAY guesses
 */

string storyOfATree(int n, vector<vector<int>> edges, int k, vector<vector<int>> guesses) {
    vector<vector<int>> adjacency(n + 1);
    for (int i = 0; i < (int) edges.size(); i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        adjacency[u].push_back(v);
        adjacency[v].push_back(u);
    }
    unordered_set<long long> guessSet;
    for (int i = 0; i < (int) guesses.size(); i++) {
        long long key = (long long) guesses[i][0] * (n + 1) + guesses[i][1];
        guessSet.insert(key);
    }
    vector<int> parent(n + 1, 0);
    vector<int> order;
    order.reserve(n);
    vector<int> stack;
    stack.push_back(1);
    parent[1] = -1;
    while (!stack.empty()) {
        int node = stack.back();
        stack.pop_back();
        order.push_back(node);
        for (int i = 0; i < (int) adjacency[node].size(); i++) {
            int neighbor = adjacency[node][i];
            if (neighbor != parent[node]) {
                parent[neighbor] = node;
                stack.push_back(neighbor);
            }
        }
    }
    vector<int> score(n + 1, 0);
    int rootScore = 0;
    for (int i = 2; i <= n; i++) {
        long long key = (long long) parent[i] * (n + 1) + i;
        if (guessSet.count(key)) {
            rootScore++;
        }
    }
    score[1] = rootScore;
    for (int i = 1; i < (int) order.size(); i++) {
        int node = order[i];
        int p = parent[node];
        int value = score[p];
        long long forwardKey = (long long) p * (n + 1) + node;
        long long backwardKey = (long long) node * (n + 1) + p;
        if (guessSet.count(forwardKey)) {
            value--;
        }
        if (guessSet.count(backwardKey)) {
            value++;
        }
        score[node] = value;
    }
    int wins = 0;
    for (int i = 1; i <= n; i++) {
        if (score[i] >= k) {
            wins++;
        }
    }
    int a = wins;
    int b = n;
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    int divisor = a;
    return to_string(wins / divisor) + "/" + to_string(n / divisor);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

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

        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int g = stoi(first_multiple_input[0]);

        int k = stoi(first_multiple_input[1]);

        vector<vector<int>> guesses(g);

        for (int i = 0; i < g; i++) {
            guesses[i].resize(2);

            string guesses_row_temp_temp;
            getline(cin, guesses_row_temp_temp);

            vector<string> guesses_row_temp = split(rtrim(guesses_row_temp_temp));

            for (int j = 0; j < 2; j++) {
                int guesses_row_item = stoi(guesses_row_temp[j]);

                guesses[i][j] = guesses_row_item;
            }
        }

        string result = storyOfATree(n, edges, k, guesses);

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
