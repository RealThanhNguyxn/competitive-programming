#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'episodeRecording' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts 2D_INTEGER_ARRAY episodes as parameter.
 */

vector<int> episodeRecording(vector<vector<int>> episodes) {
    int n = (int)episodes.size();
    bool conflict[100][2][100][2];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int a = 0; a < 2; a++) {
                for (int b = 0; b < 2; b++) {
                    int s1 = episodes[i][2 * a];
                    int e1 = episodes[i][2 * a + 1];
                    int s2 = episodes[j][2 * b];
                    int e2 = episodes[j][2 * b + 1];
                    conflict[i][a][j][b] = (s1 <= e2 && s2 <= e1);
                }
            }
        }
    }
    auto feasible = [&](int L, int R) {
        int k = R - L + 1;
        int nodes = 2 * k;
        vector<vector<int>> g(nodes);
        vector<vector<int>> gr(nodes);
        auto addImp = [&](int u, int v) {
            g[u].push_back(v);
            gr[v].push_back(u);
        };
        for (int i = L; i <= R; i++) {
            for (int j = i + 1; j <= R; j++) {
                for (int a = 0; a < 2; a++) {
                    for (int b = 0; b < 2; b++) {
                        if (conflict[i][a][j][b]) {
                            int li = 2 * (i - L) + a;
                            int lj = 2 * (j - L) + b;
                            addImp(li, lj ^ 1);
                            addImp(lj, li ^ 1);
                        }
                    }
                }
            }
        }
        vector<char> used(nodes, 0);
        vector<int> order;
        for (int s = 0; s < nodes; s++) {
            if (used[s]) {
                continue;
            }
            vector<pair<int, int>> stack;
            stack.push_back({s, 0});
            used[s] = 1;
            while (!stack.empty()) {
                int v = stack.back().first;
                int &idx = stack.back().second;
                if (idx < (int)g[v].size()) {
                    int to = g[v][idx];
                    idx++;
                    if (!used[to]) {
                        used[to] = 1;
                        stack.push_back({to, 0});
                    }
                } else {
                    order.push_back(v);
                    stack.pop_back();
                }
            }
        }
        vector<int> comp(nodes, -1);
        int compCnt = 0;
        for (int oi = (int)order.size() - 1; oi >= 0; oi--) {
            int s = order[oi];
            if (comp[s] != -1) {
                continue;
            }
            vector<int> stack;
            stack.push_back(s);
            comp[s] = compCnt;
            while (!stack.empty()) {
                int v = stack.back();
                stack.pop_back();
                for (size_t e = 0; e < gr[v].size(); e++) {
                    int to = gr[v][e];
                    if (comp[to] == -1) {
                        comp[to] = compCnt;
                        stack.push_back(to);
                    }
                }
            }
            compCnt++;
        }
        for (int i = 0; i < k; i++) {
            if (comp[2 * i] == comp[2 * i + 1]) {
                return false;
            }
        }
        return true;
    };
    int bestL = 0;
    int bestR = 0;
    int R = -1;
    for (int L = 0; L < n; L++) {
        if (R < L - 1) {
            R = L - 1;
        }
        while (R + 1 < n && feasible(L, R + 1)) {
            R++;
        }
        if (R - L > bestR - bestL) {
            bestL = L;
            bestR = R;
        }
    }
    return vector<int>{bestL + 1, bestR + 1};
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

        vector<vector<int>> episodes(n);

        for (int i = 0; i < n; i++) {
            episodes[i].resize(4);

            string episodes_row_temp_temp;
            getline(cin, episodes_row_temp_temp);

            vector<string> episodes_row_temp = split(rtrim(episodes_row_temp_temp));

            for (int j = 0; j < 4; j++) {
                int episodes_row_item = stoi(episodes_row_temp[j]);

                episodes[i][j] = episodes_row_item;
            }
        }

        vector<int> result = episodeRecording(episodes);

        for (size_t i = 0; i < result.size(); i++) {
            fout << result[i];

            if (i != result.size() - 1) {
                fout << " ";
            }
        }

        fout << "\n";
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
