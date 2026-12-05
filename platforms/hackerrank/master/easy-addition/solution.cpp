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
 *  1. INTEGER R
 *  2. 2D_INTEGER_ARRAY tree
 *  3. 2D_INTEGER_ARRAY updates
 *  4. 2D_INTEGER_ARRAY queries
 */

vector<int> solve(int R, vector<vector<int>> tree, vector<vector<int>> updates, vector<vector<int>> queries) {
    const long long MOD = 1000000007LL;
    int N = (int)tree.size() + 1;
    vector<vector<int>> adj(N);
    for (int i = 0; i < (int)tree.size(); i++) {
        int x = tree[i][0] - 1;
        int y = tree[i][1] - 1;
        if (x >= 0 && x < N && y >= 0 && y < N) {
            adj[x].push_back(y);
            adj[y].push_back(x);
        }
    }
    vector<int> depth(N, 0);
    vector<int> parent0(N, -1);
    vector<int> order;
    order.reserve(N);
    vector<int> stack;
    stack.push_back(0);
    parent0[0] = -1;
    depth[0] = 0;
    while (!stack.empty()) {
        int x = stack.back();
        stack.pop_back();
        order.push_back(x);
        for (int i = 0; i < (int)adj[x].size(); i++) {
            int y = adj[x][i];
            if (y != parent0[x]) {
                parent0[y] = x;
                depth[y] = depth[x] + 1;
                stack.push_back(y);
            }
        }
    }
    int LOG = 20;
    vector<vector<int>> up(LOG, vector<int>(N, -1));
    for (int i = 0; i < N; i++) {
        up[0][i] = parent0[i];
    }
    for (int k = 1; k < LOG; k++) {
        for (int i = 0; i < N; i++) {
            int mid = up[k - 1][i];
            up[k][i] = (mid == -1 ? -1 : up[k - 1][mid]);
        }
    }
    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) {
            int tmp = a;
            a = b;
            b = tmp;
        }
        int diff = depth[a] - depth[b];
        for (int k = 0; k < LOG; k++) {
            if ((diff >> k) & 1) {
                a = up[k][a];
            }
        }
        if (a == b) {
            return a;
        }
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[k][a] != up[k][b]) {
                a = up[k][a];
                b = up[k][b];
            }
        }
        return parent0[a];
    };
    long long Rmod = ((R % MOD) + MOD) % MOD;
    long long invR = 1;
    long long basePow = Rmod;
    long long expPow = MOD - 2;
    while (expPow > 0) {
        if (expPow & 1LL) {
            invR = invR * basePow % MOD;
        }
        basePow = basePow * basePow % MOD;
        expPow >>= 1;
    }
    vector<long long> powR(N + 5, 1);
    vector<long long> powInvR(N + 5, 1);
    for (int i = 1; i < N + 5; i++) {
        powR[i] = powR[i - 1] * Rmod % MOD;
        powInvR[i] = powInvR[i - 1] * invR % MOD;
    }
    vector<long long> diffUp((size_t)N * 3, 0);
    vector<long long> diffDown((size_t)N * 3, 0);
    auto addDiff = [&](vector<long long> &diff, int node, long long c0, long long c1, long long c2, bool isAdd) {
        size_t baseIdx = (size_t)node * 3;
        if (isAdd) {
            diff[baseIdx] = (diff[baseIdx] + c0) % MOD;
            diff[baseIdx + 1] = (diff[baseIdx + 1] + c1) % MOD;
            diff[baseIdx + 2] = (diff[baseIdx + 2] + c2) % MOD;
        } else {
            diff[baseIdx] = (diff[baseIdx] - c0 + MOD) % MOD;
            diff[baseIdx + 1] = (diff[baseIdx + 1] - c1 + MOD) % MOD;
            diff[baseIdx + 2] = (diff[baseIdx + 2] - c2 + MOD) % MOD;
        }
    };
    for (int ui = 0; ui < (int)updates.size(); ui++) {
        long long a1 = updates[ui][0];
        long long d1 = updates[ui][1];
        long long a2 = updates[ui][2];
        long long d2 = updates[ui][3];
        int A = updates[ui][4] - 1;
        int B = updates[ui][5] - 1;
        if (A < 0 || A >= N || B < 0 || B >= N) {
            continue;
        }
        long long alpha = (a1 % MOD) * (a2 % MOD) % MOD;
        long long beta = ((a1 % MOD) * (d2 % MOD) + (a2 % MOD) * (d1 % MOD)) % MOD;
        long long gamma = (d1 % MOD) * (d2 % MOD) % MOD;
        int L = lca(A, B);
        int da = depth[A];
        int dL = depth[L];
        long long daMod = da % MOD;
        long long C2 = gamma;
        long long C1 = (MOD - (beta + 2 * gamma % MOD * daMod) % MOD) % MOD;
        long long C0 = (alpha + beta * daMod) % MOD;
        C0 = (C0 + gamma * daMod % MOD * daMod) % MOD;
        long long scaleUp = powR[da];
        C0 = C0 * scaleUp % MOD;
        C1 = C1 * scaleUp % MOD;
        C2 = C2 * scaleUp % MOD;
        addDiff(diffUp, A, C0, C1, C2, true);
        int pL = parent0[L];
        if (pL != -1) {
            addDiff(diffUp, pL, C0, C1, C2, false);
        }
        if (B != L) {
            long long offset = (long long)da - 2LL * dL;
            long long offMod = ((offset % MOD) + MOD) % MOD;
            long long D2 = gamma;
            long long D1 = (beta + 2 * gamma % MOD * offMod) % MOD;
            long long D0 = (alpha + beta * offMod) % MOD;
            D0 = (D0 + gamma * offMod % MOD * offMod) % MOD;
            long long scaleDown = offset >= 0 ? powR[(size_t)offset] : powInvR[(size_t)(-offset)];
            D0 = D0 * scaleDown % MOD;
            D1 = D1 * scaleDown % MOD;
            D2 = D2 * scaleDown % MOD;
            addDiff(diffDown, B, D0, D1, D2, true);
            addDiff(diffDown, L, D0, D1, D2, false);
        }
    }
    for (int idx = (int)order.size() - 1; idx >= 0; idx--) {
        int x = order[idx];
        int par = parent0[x];
        if (par != -1) {
            for (int k = 0; k < 3; k++) {
                diffUp[(size_t)par * 3 + k] = (diffUp[(size_t)par * 3 + k] + diffUp[(size_t)x * 3 + k]) % MOD;
                diffDown[(size_t)par * 3 + k] = (diffDown[(size_t)par * 3 + k] + diffDown[(size_t)x * 3 + k]) % MOD;
            }
        }
    }
    vector<long long> nodeVal(N, 0);
    for (int x = 0; x < N; x++) {
        long long dx = depth[x];
        long long dx2 = dx * dx % MOD;
        long long upPoly = (diffUp[(size_t)x * 3] + diffUp[(size_t)x * 3 + 1] * dx) % MOD;
        upPoly = (upPoly + diffUp[(size_t)x * 3 + 2] * dx2) % MOD;
        long long downPoly = (diffDown[(size_t)x * 3] + diffDown[(size_t)x * 3 + 1] * dx) % MOD;
        downPoly = (downPoly + diffDown[(size_t)x * 3 + 2] * dx2) % MOD;
        long long val = powInvR[depth[x]] * upPoly % MOD;
        val = (val + powR[depth[x]] * downPoly) % MOD;
        nodeVal[x] = val;
    }
    vector<long long> pref(N, 0);
    for (int i = 0; i < (int)order.size(); i++) {
        int x = order[i];
        pref[x] = nodeVal[x];
        if (parent0[x] != -1) {
            pref[x] = (pref[x] + pref[parent0[x]]) % MOD;
        }
    }
    vector<int> ans;
    ans.reserve(queries.size());
    for (int i = 0; i < (int)queries.size(); i++) {
        int u = queries[i][0] - 1;
        int v = queries[i][1] - 1;
        int w = lca(u, v);
        long long res = (pref[u] + pref[v]) % MOD;
        res = (res - 2 * pref[w] % MOD + MOD) % MOD;
        res = (res + nodeVal[w]) % MOD;
        ans.push_back((int)res);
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

    int R = stoi(first_multiple_input[1]);

    vector<vector<int>> tree(n - 1);

    for (int i = 0; i < n - 1; i++) {
        tree[i].resize(2);

        string tree_row_temp_temp;
        getline(cin, tree_row_temp_temp);

        vector<string> tree_row_temp = split(rtrim(tree_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int tree_row_item = stoi(tree_row_temp[j]);

            tree[i][j] = tree_row_item;
        }
    }

    string second_multiple_input_temp;
    getline(cin, second_multiple_input_temp);

    vector<string> second_multiple_input = split(rtrim(second_multiple_input_temp));

    int u = stoi(second_multiple_input[0]);

    int q = stoi(second_multiple_input[1]);

    vector<vector<int>> updates(u);

    for (int i = 0; i < u; i++) {
        updates[i].resize(6);

        string updates_row_temp_temp;
        getline(cin, updates_row_temp_temp);

        vector<string> updates_row_temp = split(rtrim(updates_row_temp_temp));

        for (int j = 0; j < 6; j++) {
            int updates_row_item = stoi(updates_row_temp[j]);

            updates[i][j] = updates_row_item;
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

    vector<int> result = solve(R, tree, updates, queries);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << "\n";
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
