#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY supervisors
 *  2. 2D_INTEGER_ARRAY groups
 */
int solve(vector<int> supervisors, vector<vector<int>> groups) {
    const long long MOD = 1000000007LL;
    int n = (int)supervisors.size() + 1;
    vector<vector<int>> children(n + 1);
    for (int i = 2; i <= n; i++) {
        int p = supervisors[i - 2];
        children[p].push_back(i);
    }
    vector<int> order;
    order.reserve(n);
    vector<int> stack;
    stack.push_back(1);
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        order.push_back(u);
        for (int v : children[u]) {
            stack.push_back(v);
        }
    }
    vector<int> h(n + 1, 1);
    vector<int> hmax(n + 1, 1);
    int leafCount = 0;
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        if (children[u].empty()) {
            h[u] = 1;
            hmax[u] = 1;
            leafCount++;
        } else {
            int mn = INT_MAX;
            int mx = 0;
            for (int v : children[u]) {
                mn = min(mn, h[v]);
                mx = max(mx, hmax[v]);
            }
            h[u] = mn + 1;
            hmax[u] = max(mx, h[u]);
        }
    }
    int maxH = hmax[1];
    vector<int> isComp(n + 1, 0);
    for (int u = 1; u <= n; u++) {
        if ((int)children[u].size() != 1 || u == 1) {
            isComp[u] = 1;
        }
    }
    struct EdgeInfo {
        int v;
        int k;
        int top;
    };
    vector<vector<EdgeInfo>> compChildren(n + 1);
    for (int u = 1; u <= n; u++) {
        if (!isComp[u]) {
            continue;
        }
        for (int c0 : children[u]) {
            int v = c0;
            int k = 0;
            while (!isComp[v]) {
                v = children[v][0];
                k++;
            }
            EdgeInfo e;
            e.v = v;
            e.k = k;
            e.top = c0;
            compChildren[u].push_back(e);
        }
    }
    unordered_map<long long, long long> sumD;
    sumD.reserve(groups.size() * 2);
    for (auto &g : groups) {
        long long d = g[0];
        long long p = g[1];
        sumD[p] += d;
    }
    long long answer = 0;
    vector<int> down(n + 1, 0);
    vector<int> visited;
    visited.reserve(n);
    vector<int> stack2;
    for (auto &kv : sumD) {
        long long pLL = kv.first;
        long long dsum = kv.second;
        long long groupsCount;
        if (pLL > maxH) {
            groupsCount = leafCount;
        } else {
            int p = (int)pLL;
            long long internalDown1 = 0;
            visited.clear();
            stack2.clear();
            stack2.push_back(1);
            while (!stack2.empty()) {
                int u = stack2.back();
                stack2.pop_back();
                visited.push_back(u);
                for (auto &e : compChildren[u]) {
                    if (hmax[e.v] >= p) {
                        stack2.push_back(e.v);
                    }
                }
            }
            for (int i = (int)visited.size() - 1; i >= 0; i--) {
                int u = visited[i];
                if (compChildren[u].empty()) {
                    down[u] = 1;
                } else {
                    int minChild = INT_MAX;
                    for (auto &e : compChildren[u]) {
                        int downPath;
                        if (hmax[e.top] < p) {
                            downPath = h[e.top];
                        } else {
                            int downV;
                            if (hmax[e.v] < p) {
                                downV = h[e.v];
                            } else {
                                downV = down[e.v];
                            }
                            if (e.k == 0) {
                                downPath = downV;
                            } else {
                                downPath = ((downV + e.k - 1) % p) + 1;
                                int first = (p - downV + 1) % p;
                                if (first == 0) {
                                    first = p;
                                }
                                if (first <= e.k) {
                                    internalDown1 += 1 + (e.k - first) / p;
                                }
                            }
                        }
                        if (downPath < minChild) {
                            minChild = downPath;
                        }
                    }
                    if (minChild == p) {
                        down[u] = 1;
                    } else {
                        down[u] = minChild + 1;
                    }
                    if (down[u] == 1) {
                        internalDown1++;
                    }
                }
            }
            groupsCount = (long long)leafCount + internalDown1;
        }
        answer = (answer + (dsum % MOD) * (groupsCount % MOD)) % MOD;
    }
    return (int)answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    string supervisors_temp_temp;
    getline(cin, supervisors_temp_temp);

    vector<string> supervisors_temp = split(rtrim(supervisors_temp_temp));

    vector<int> supervisors(n - 1);

    for (int i = 0; i < n - 1; i++) {
        int supervisors_item = stoi(supervisors_temp[i]);

        supervisors[i] = supervisors_item;
    }

    vector<vector<int>> groups(m);

    for (int i = 0; i < m; i++) {
        groups[i].resize(2);

        string groups_row_temp_temp;
        getline(cin, groups_row_temp_temp);

        vector<string> groups_row_temp = split(rtrim(groups_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int groups_row_item = stoi(groups_row_temp[j]);

            groups[i][j] = groups_row_item;
        }
    }

    int result = solve(supervisors, groups);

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
