#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts 2D_INTEGER_ARRAY restaurants as parameter.
 */

long long solve(vector<vector<int>> restaurants) {
    int n = restaurants.size();
    if (n == 0) {
        return 0;
    }
    vector<int> idx(n);
    for (int i = 0; i < n; i++) {
        idx[i] = i;
    }
    sort(idx.begin(), idx.end(), [&](int a, int b) {
        return restaurants[a][0] < restaurants[b][0];
    });
    vector<int> rankv(n);
    for (int i = 0; i < n; i++) {
        rankv[idx[i]] = i;
    }
    vector<long long> bit(n + 2, 0);
    function<void(int, long long)> bitAdd = [&](int id, long long val) {
        id = id + 1;
        while (id < (int)bit.size()) {
            bit[id] += val;
            id += id & (-id);
        }
    };
    function<long long(int)> bitSum = [&](int id) {
        if (id < 0) {
            return 0LL;
        }
        id = id + 1;
        long long sum = 0;
        while (id > 0) {
            sum += bit[id];
            id -= id & (-id);
        }
        return sum;
    };
    const long long NEG = (long long)-4e18;
    vector<long long> segL(4 * n, NEG);
    vector<long long> segR(4 * n, NEG);
    vector<long long> lazyL(4 * n, 0);
    vector<long long> lazyR(4 * n, 0);
    function<void(int)> segPush = [&](int node) {
        if (lazyL[node] != 0 || lazyR[node] != 0) {
            for (int child = node * 2; child <= node * 2 + 1; child++) {
                segL[child] += lazyL[node];
                lazyL[child] += lazyL[node];
                segR[child] += lazyR[node];
                lazyR[child] += lazyR[node];
            }
            lazyL[node] = 0;
            lazyR[node] = 0;
        }
    };
    function<void(int, int, int, int, int, long long, int)> rangeAdd;
    rangeAdd = [&](int node, int l, int r, int ql, int qr, long long val, int which) {
        if (qr < l || r < ql) {
            return;
        }
        if (ql <= l && r <= qr) {
            if (which == 0) {
                segL[node] += val;
                lazyL[node] += val;
            } else {
                segR[node] += val;
                lazyR[node] += val;
            }
            return;
        }
        segPush(node);
        int mid = (l + r) / 2;
        rangeAdd(node * 2, l, mid, ql, qr, val, which);
        rangeAdd(node * 2 + 1, mid + 1, r, ql, qr, val, which);
        segL[node] = max(segL[node * 2], segL[node * 2 + 1]);
        segR[node] = max(segR[node * 2], segR[node * 2 + 1]);
    };
    function<long long(int, int, int, int, int, int)> rangeQuery;
    rangeQuery = [&](int node, int l, int r, int ql, int qr, int which) {
        if (qr < l || r < ql) {
            return NEG;
        }
        if (ql <= l && r <= qr) {
            if (which == 0) {
                return segL[node];
            } else {
                return segR[node];
            }
        }
        segPush(node);
        int mid = (l + r) / 2;
        return max(rangeQuery(node * 2, l, mid, ql, qr, which), rangeQuery(node * 2 + 1, mid + 1, r, ql, qr, which));
    };
    function<void(int, int, int, int, long long, long long)> pointSet;
    pointSet = [&](int node, int l, int r, int id, long long valL, long long valR) {
        if (l == r) {
            segL[node] = valL;
            segR[node] = valR;
            lazyL[node] = 0;
            lazyR[node] = 0;
            return;
        }
        segPush(node);
        int mid = (l + r) / 2;
        if (id <= mid) {
            pointSet(node * 2, l, mid, id, valL, valR);
        } else {
            pointSet(node * 2 + 1, mid + 1, r, id, valL, valR);
        }
        segL[node] = max(segL[node * 2], segL[node * 2 + 1]);
        segR[node] = max(segR[node * 2], segR[node * 2 + 1]);
    };
    long long ans = 0;
    for (int i = 0; i < n; i++) {
        int rn = rankv[i];
        long long pref = bitSum(rn - 1);
        long long best = 0;
        if (rn > 0) {
            long long bestL = rangeQuery(1, 0, n - 1, 0, rn - 1, 0);
            if (bestL > NEG / 2) {
                best = max(best, bestL - pref);
            }
        }
        if (rn < n - 1) {
            long long bestR = rangeQuery(1, 0, n - 1, rn + 1, n - 1, 1);
            if (bestR > NEG / 2) {
                best = max(best, bestR + pref);
            }
        }
        long long dp = (long long)restaurants[i][1] + best;
        ans = max(ans, dp);
        long long B = restaurants[i][2];
        if (rn + 1 <= n - 1) {
            rangeAdd(1, 0, n - 1, rn + 1, n - 1, B, 0);
        }
        rangeAdd(1, 0, n - 1, rn, n - 1, -B, 1);
        long long valL = dp + pref;
        long long valR = dp - (pref + B);
        pointSet(1, 0, n - 1, rn, valL, valR);
        bitAdd(rn, B);
    }
    return ans;
}

int main(){
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    vector<vector<int>> restaurants(n);

    for (int i = 0; i < n; i++) {
        restaurants[i].resize(3);

        string restaurants_row_temp_temp;
        getline(cin, restaurants_row_temp_temp);

        vector<string> restaurants_row_temp = split(rtrim(restaurants_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int restaurants_row_item = stoi(restaurants_row_temp[j]);

            restaurants[i][j] = restaurants_row_item;
        }
    }

    long long result = solve(restaurants);

    fout << result << "\n";

    fout.close();

    return 0;}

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
