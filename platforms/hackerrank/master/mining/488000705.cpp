#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'mining' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. 2D_INTEGER_ARRAY mines
 */

long mining(int k, vector<vector<int>> mines) {
    int n = (int)mines.size();
    vector<pair<long long, long long>> pts(n);
    for (int i = 0; i < n; i++) {
        pts[i].first = mines[i][0];
        pts[i].second = mines[i][1];
    }
    sort(pts.begin(), pts.end());
    vector<long long> x(n);
    vector<long long> w(n);
    for (int i = 0; i < n; i++) {
        x[i] = pts[i].first;
        w[i] = pts[i].second;
    }
    vector<long long> prefW(n + 1, 0);
    vector<long long> prefWX(n + 1, 0);
    for (int i = 0; i < n; i++) {
        prefW[i + 1] = prefW[i] + w[i];
        prefWX[i + 1] = prefWX[i] + w[i] * x[i];
    }
    vector<long long> cost((size_t)n * (n + 1) / 2, 0);
    for (int l = 0; l < n; l++) {
        int p = l;
        size_t base = (size_t)l * n - (size_t)l * (l + 1) / 2;
        for (int r = l; r < n; r++) {
            long long total = prefW[r + 1] - prefW[l];
            while (p < r && (prefW[p + 1] - prefW[l]) * 2 < total) {
                p++;
            }
            long long leftW = prefW[p] - prefW[l];
            long long leftWX = prefWX[p] - prefWX[l];
            long long rightW = prefW[r + 1] - prefW[p + 1];
            long long rightWX = prefWX[r + 1] - prefWX[p + 1];
            cost[base + r] = x[p] * leftW - leftWX + rightWX - x[p] * rightW;
        }
    }
    const long long INF = (long long)4e18;
    vector<long long> dpPrev(n + 1, INF);
    vector<long long> dpCurr(n + 1, INF);
    dpPrev[0] = 0;
    struct Frame {
        int l;
        int r;
        int optL;
        int optR;
    };
    vector<Frame> stack;
    for (int t = 1; t <= k; t++) {
        fill(dpCurr.begin(), dpCurr.end(), INF);
        stack.clear();
        stack.push_back({t, n, t - 1, n - 1});
        while (!stack.empty()) {
            Frame fr = stack.back();
            stack.pop_back();
            if (fr.l > fr.r) {
                continue;
            }
            int mid = (fr.l + fr.r) / 2;
            int jEnd = min(fr.optR, mid - 1);
            long long bestVal = INF;
            int bestJ = fr.optL;
            size_t idx = (size_t)fr.optL * n - (size_t)fr.optL * (fr.optL + 1) / 2 + (mid - 1);
            for (int j = fr.optL; j <= jEnd; j++) {
                if (dpPrev[j] != INF) {
                    long long cand = dpPrev[j] + cost[idx];
                    if (cand < bestVal) {
                        bestVal = cand;
                        bestJ = j;
                    }
                }
                idx += (size_t)(n - j - 1);
            }
            dpCurr[mid] = bestVal;
            stack.push_back({mid + 1, fr.r, bestJ, fr.optR});
            stack.push_back({fr.l, mid - 1, fr.optL, bestJ});
        }
        dpPrev.swap(dpCurr);
    }
    return (long)dpPrev[n];
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    vector<vector<int>> mines(n);

    for (int i = 0; i < n; i++) {
        mines[i].resize(2);

        string mines_row_temp_temp;
        getline(cin, mines_row_temp_temp);

        vector<string> mines_row_temp = split(rtrim(mines_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int mines_row_item = stoi(mines_row_temp[j]);

            mines[i][j] = mines_row_item;
        }
    }

    long result = mining(k, mines);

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
