#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts INTEGER_ARRAY arr as parameter.
 */

vector<long long> solve(vector<int> arr) {
    int n = (int)arr.size();
    vector<long long> ans;
    ans.reserve(n);
    if (n == 0) {
        return ans;
    }
    vector<int> parentVal(n + 1, 0);
    vector<int> depthVal(n + 1, 0);
    vector<vector<int>> children(n + 1);
    int root = arr[0];
    parentVal[root] = -1;
    depthVal[root] = 0;
    set<int> inserted;
    inserted.insert(root);
    for (int i = 1; i < n; ++i) {
        int x = arr[i];
        auto it = inserted.lower_bound(x);
        int succ = -1;
        int pred = -1;
        if (it != inserted.end()) {
            succ = *it;
        }
        if (it != inserted.begin()) {
            auto it2 = it;
            --it2;
            pred = *it2;
        }
        int p;
        if (pred == -1) {
            p = succ;
        } else if (succ == -1) {
            p = pred;
        } else if (depthVal[pred] > depthVal[succ]) {
            p = pred;
        } else {
            p = succ;
        }
        parentVal[x] = p;
        depthVal[x] = depthVal[p] + 1;
        children[p].push_back(x);
        inserted.insert(x);
    }
    vector<int> heavy(n + 1, -1);
    vector<int> sz(n + 1, 0);
    vector<int> order;
    order.reserve(n);
    vector<int> stack;
    stack.push_back(root);
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        order.push_back(u);
        for (int v : children[u]) {
            stack.push_back(v);
        }
    }
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        sz[u] = 1;
        int maxSub = 0;
        for (int v : children[u]) {
            sz[u] += sz[v];
            if (sz[v] > maxSub) {
                maxSub = sz[v];
                heavy[u] = v;
            }
        }
    }
    vector<int> head(n + 1, 0);
    vector<int> pos(n + 1, 0);
    int curPos = 0;
    vector<pair<int, int>> stack2;
    stack2.push_back(make_pair(root, root));
    while (!stack2.empty()) {
        pair<int, int> cur = stack2.back();
        stack2.pop_back();
        int x = cur.first;
        int curHead = cur.second;
        while (x != -1) {
            head[x] = curHead;
            pos[x] = curPos;
            ++curPos;
            for (int v : children[x]) {
                if (v != heavy[x]) {
                    stack2.push_back(make_pair(v, v));
                }
            }
            x = heavy[x];
        }
    }
    struct Fenwick {
        int n;
        vector<long long> b1;
        vector<long long> b2;
        Fenwick(int n_) : n(n_), b1(n_ + 2, 0), b2(n_ + 2, 0) {
        }
        void add1(vector<long long>& b, int idx, long long v) {
            for (int i = idx; i <= n; i += i & -i) {
                b[i] += v;
            }
        }
        long long sum1(const vector<long long>& b, int idx) {
            long long res = 0;
            for (int i = idx; i > 0; i -= i & -i) {
                res += b[i];
            }
            return res;
        }
        void rangeAdd(int l, int r, long long v) {
            int L = l + 1;
            int R = r + 1;
            add1(b1, L, v);
            if (R + 1 <= n) {
                add1(b1, R + 1, -v);
            }
            add1(b2, L, v * (L - 1));
            if (R + 1 <= n) {
                add1(b2, R + 1, -v * R);
            }
        }
        long long prefixSum(int x) {
            int P = x + 1;
            return sum1(b1, P) * P - sum1(b2, P);
        }
        long long rangeSum(int l, int r) {
            long long res = prefixSum(r);
            if (l > 0) {
                res -= prefixSum(l - 1);
            }
            return res;
        }
    };
    Fenwick fw(n);
    auto pathAddToRoot = [&](int x) {
        while (head[x] != head[root]) {
            fw.rangeAdd(pos[head[x]], pos[x], 1);
            x = parentVal[head[x]];
        }
        fw.rangeAdd(pos[root], pos[x], 1);
    };
    auto pathSumToRoot = [&](int y) {
        long long res = 0;
        int x = y;
        while (head[x] != head[root]) {
            res += fw.rangeSum(pos[head[x]], pos[x]);
            x = parentVal[head[x]];
        }
        res += fw.rangeSum(pos[root], pos[x]);
        return res;
    };
    long long totalPairs = 0;
    long long sumDepthExisting = 0;
    long long existingCount = 0;
    for (int i = 0; i < n; ++i) {
        int x = arr[i];
        long long S = 0;
        if (existingCount > 0) {
            long long ancSum = pathSumToRoot(parentVal[x]);
            S = existingCount * (depthVal[x] + 2) + sumDepthExisting - 2 * ancSum;
        }
        totalPairs += S;
        ans.push_back(totalPairs);
        pathAddToRoot(x);
        sumDepthExisting += depthVal[x];
        ++existingCount;
    }
    return ans;
}

int main(){
    ofstream fout(getenv("OUTPUT_PATH"));

    string arr_count_temp;
    getline(cin, arr_count_temp);

    int arr_count = stoi(ltrim(rtrim(arr_count_temp)));

    string arr_temp_temp;
    getline(cin, arr_temp_temp);

    vector<string> arr_temp = split(rtrim(arr_temp_temp));

    vector<int> arr(arr_count);

    for (int i = 0; i < arr_count; i++) {
        int arr_item = stoi(arr_temp[i]);

        arr[i] = arr_item;
    }

    vector<long long> result = solve(arr);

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
