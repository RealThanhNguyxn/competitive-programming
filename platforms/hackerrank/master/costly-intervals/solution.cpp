#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'costlyIntervals' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER k
 *  3. INTEGER_ARRAY A
 */

vector<int> costlyIntervals(int n, int k, vector<int> A) {
    // Return a list of length n consisting of the answers
    vector<int> ans(n, -1);
    if (n == 0) {
        return ans;
    }
    if (k <= 0) {
        for (int i = 0; i < n; i++) {
            ans[i] = n;
        }
        return ans;
    }
    int LOG = 1;
    while ((1 << LOG) <= n) {
        LOG++;
    }
    vector<vector<int>> stMax(LOG, vector<int>(n));
    vector<vector<int>> stMin(LOG, vector<int>(n));
    for (int i = 0; i < n; i++) {
        stMax[0][i] = A[i];
        stMin[0][i] = A[i];
    }
    for (int j = 1; j < LOG; j++) {
        for (int i = 0; i + (1 << j) <= n; i++) {
            stMax[j][i] = max(stMax[j - 1][i], stMax[j - 1][i + (1 << (j - 1))]);
            stMin[j][i] = min(stMin[j - 1][i], stMin[j - 1][i + (1 << (j - 1))]);
        }
    }
    vector<int> lg(n + 1);
    lg[1] = 0;
    for (int i = 2; i <= n; i++) {
        lg[i] = lg[i / 2] + 1;
    }
    function<int(int, int)> rangeMax = [&](int l, int r) {
        int j = lg[r - l + 1];
        return max(stMax[j][l], stMax[j][r - (1 << j) + 1]);
    };
    function<int(int, int)> rangeMin = [&](int l, int r) {
        int j = lg[r - l + 1];
        return min(stMin[j][l], stMin[j][r - (1 << j) + 1]);
    };
    int SZ = 1;
    while (SZ < n) {
        SZ = SZ * 2;
    }
    vector<int> seg(2 * SZ, -1);
    function<void(int, int, int)> rangeUpdate = [&](int l, int r, int val) {
        int left = l + SZ;
        int right = r + SZ;
        while (left <= right) {
            if (left % 2 == 1) {
                seg[left] = max(seg[left], val);
                left++;
            }
            if (right % 2 == 0) {
                seg[right] = max(seg[right], val);
                right--;
            }
            left = left / 2;
            right = right / 2;
        }
    };
    struct SegInfo {
        int orv;
        int andv;
        int l;
        int r;
    };
    vector<SegInfo> prev;
    vector<SegInfo> cur;
    for (int r = 0; r < n; r++) {
        cur.clear();
        SegInfo first;
        first.orv = A[r];
        first.andv = A[r];
        first.l = r;
        first.r = r;
        cur.push_back(first);
        for (int i = 0; i < (int)prev.size(); i++) {
            int nor = prev[i].orv | A[r];
            int nand = prev[i].andv & A[r];
            if (nor == cur.back().orv && nand == cur.back().andv) {
                cur.back().l = prev[i].l;
            } else {
                SegInfo ns;
                ns.orv = nor;
                ns.andv = nand;
                ns.l = prev[i].l;
                ns.r = prev[i].r;
                cur.push_back(ns);
            }
        }
        for (int i = 0; i < (int)cur.size(); i++) {
            int D = cur[i].orv - cur[i].andv;
            if (D < k) {
                continue;
            }
            int C = D - k;
            int lo = cur[i].l;
            int hi = cur[i].r;
            int best = -1;
            while (lo <= hi) {
                int mid = (lo + hi) / 2;
                int mx = rangeMax(mid, r);
                int mn = rangeMin(mid, r);
                if (mx - mn <= C) {
                    best = mid;
                    hi = mid - 1;
                } else {
                    lo = mid + 1;
                }
            }
            if (best != -1) {
                rangeUpdate(best, r, r - best + 1);
            }
        }
        prev = cur;
    }
    for (int i = 0; i < n; i++) {
        int idx = i + SZ;
        int best = -1;
        while (idx >= 1) {
            best = max(best, seg[idx]);
            idx = idx / 2;
        }
        ans[i] = best;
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

    string A_temp_temp;
    getline(cin, A_temp_temp);

    vector<string> A_temp = split(rtrim(A_temp_temp));

    vector<int> A(n);

    for (int i = 0; i < n; i++) {
        int A_item = stoi(A_temp[i]);

        A[i] = A_item;
    }

    vector<int> result = costlyIntervals(n, k, A);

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
