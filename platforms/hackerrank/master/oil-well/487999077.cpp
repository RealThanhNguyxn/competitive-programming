#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'oilWell' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts 2D_INTEGER_ARRAY blocks as parameter.
 */

int oilWell(vector<vector<int>> blocks) {
    int r = (int)blocks.size();
    int c = (int)blocks[0].size();
    vector<pair<int, int>> points;
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (blocks[i][j] == 1) {
                points.push_back(make_pair(i, j));
            }
        }
    }
    if (points.empty()) {
        return 0;
    }
    vector<int> xs;
    vector<int> ys;
    for (int i = 0; i < (int)points.size(); i++) {
        xs.push_back(points[i].first);
        ys.push_back(points[i].second);
    }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    int nx = (int)xs.size();
    int ny = (int)ys.size();
    vector<vector<int>> colCnt(r, vector<int>(c + 1, 0));
    vector<vector<int>> colSum(r, vector<int>(c + 1, 0));
    vector<vector<int>> rowCnt(c, vector<int>(r + 1, 0));
    vector<vector<int>> rowSum(c, vector<int>(r + 1, 0));
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            int v = (blocks[i][j] == 1) ? 1 : 0;
            colCnt[i][j + 1] = colCnt[i][j] + v;
            colSum[i][j + 1] = colSum[i][j] + v * j;
            rowCnt[j][i + 1] = rowCnt[j][i] + v;
            rowSum[j][i + 1] = rowSum[j][i] + v * i;
        }
    }
    auto rangeCntCol = [&](int x, int y1, int y2) -> int {
        return colCnt[x][y2 + 1] - colCnt[x][y1];
    };
    auto rangeSumCol = [&](int x, int y1, int y2) -> int {
        return colSum[x][y2 + 1] - colSum[x][y1];
    };
    auto stripCol = [&](int x, int y1, int y2, int W) -> int {
        int H = y2 - y1;
        int cnt = rangeCntCol(x, y1, y2);
        if (cnt == 0) {
            return 0;
        }
        if (W >= H) {
            return cnt * W;
        }
        int total = 0;
        if (2 * W >= H) {
            int B = y2 - W;
            int A = y1 + W;
            int cnt1 = rangeCntCol(x, y1, B);
            int sum1 = rangeSumCol(x, y1, B);
            total += cnt1 * y2 - sum1;
            if (B + 1 <= A - 1) {
                int cnt2 = rangeCntCol(x, B + 1, A - 1);
                total += cnt2 * W;
            }
            int lo3 = max(A, B + 1);
            if (lo3 <= y2) {
                int cnt3 = rangeCntCol(x, lo3, y2);
                int sum3 = rangeSumCol(x, lo3, y2);
                total += sum3 - cnt3 * y1;
            }
        } else {
            int mid = (y1 + y2) / 2;
            int cnt1 = rangeCntCol(x, y1, mid);
            int sum1 = rangeSumCol(x, y1, mid);
            total += cnt1 * y2 - sum1;
            if (mid + 1 <= y2) {
                int cnt2 = rangeCntCol(x, mid + 1, y2);
                int sum2 = rangeSumCol(x, mid + 1, y2);
                total += sum2 - cnt2 * y1;
            }
        }
        return total;
    };
    auto rangeCntRow = [&](int y, int x1, int x2) -> int {
        return rowCnt[y][x2 + 1] - rowCnt[y][x1];
    };
    auto rangeSumRow = [&](int y, int x1, int x2) -> int {
        return rowSum[y][x2 + 1] - rowSum[y][x1];
    };
    auto stripRow = [&](int y, int x1, int x2, int H) -> int {
        int W = x2 - x1;
        int cnt = rangeCntRow(y, x1, x2);
        if (cnt == 0) {
            return 0;
        }
        if (H >= W) {
            return cnt * H;
        }
        int total = 0;
        if (2 * H >= W) {
            int B = x2 - H;
            int A = x1 + H;
            int cnt1 = rangeCntRow(y, x1, B);
            int sum1 = rangeSumRow(y, x1, B);
            total += cnt1 * x2 - sum1;
            if (B + 1 <= A - 1) {
                int cnt2 = rangeCntRow(y, B + 1, A - 1);
                total += cnt2 * H;
            }
            int lo3 = max(A, B + 1);
            if (lo3 <= x2) {
                int cnt3 = rangeCntRow(y, lo3, x2);
                int sum3 = rangeSumRow(y, lo3, x2);
                total += sum3 - cnt3 * x1;
            }
        } else {
            int mid = (x1 + x2) / 2;
            int cnt1 = rangeCntRow(y, x1, mid);
            int sum1 = rangeSumRow(y, x1, mid);
            total += cnt1 * x2 - sum1;
            if (mid + 1 <= x2) {
                int cnt2 = rangeCntRow(y, mid + 1, x2);
                int sum2 = rangeSumRow(y, mid + 1, x2);
                total += sum2 - cnt2 * x1;
            }
        }
        return total;
    };
    const int INF = 1000000000;
    vector<int> dp(nx * nx * ny * ny, INF);
    auto DP = [&](int i1, int i2, int j1, int j2) -> int& {
        return dp[((i1 * nx + i2) * ny + j1) * ny + j2];
    };
    for (int i = 0; i < (int)points.size(); i++) {
        int xi = lower_bound(xs.begin(), xs.end(), points[i].first) - xs.begin();
        int yi = lower_bound(ys.begin(), ys.end(), points[i].second) - ys.begin();
        DP(xi, xi, yi, yi) = 0;
    }
    for (int i1 = nx - 1; i1 >= 0; i1--) {
        for (int i2 = i1; i2 < nx; i2++) {
            for (int j1 = ny - 1; j1 >= 0; j1--) {
                for (int j2 = j1; j2 < ny; j2++) {
                    int best = DP(i1, i2, j1, j2);
                    int x1 = xs[i1];
                    int x2 = xs[i2];
                    int y1 = ys[j1];
                    int y2 = ys[j2];
                    int W = x2 - x1;
                    int H = y2 - y1;
                    if (i1 < i2) {
                        int cand = DP(i1 + 1, i2, j1, j2) + stripCol(x1, y1, y2, W);
                        best = min(best, cand);
                        cand = DP(i1, i2 - 1, j1, j2) + stripCol(x2, y1, y2, W);
                        best = min(best, cand);
                    }
                    if (j1 < j2) {
                        int cand = DP(i1, i2, j1 + 1, j2) + stripRow(y1, x1, x2, H);
                        best = min(best, cand);
                        cand = DP(i1, i2, j1, j2 - 1) + stripRow(y2, x1, x2, H);
                        best = min(best, cand);
                    }
                    DP(i1, i2, j1, j2) = best;
                }
            }
        }
    }
    return DP(0, nx - 1, 0, ny - 1);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int r = stoi(first_multiple_input[0]);

    int c = stoi(first_multiple_input[1]);

    vector<vector<int>> blocks(r);

    for (int i = 0; i < r; i++) {
        blocks[i].resize(c);

        string blocks_row_temp_temp;
        getline(cin, blocks_row_temp_temp);

        vector<string> blocks_row_temp = split(rtrim(blocks_row_temp_temp));

        for (int j = 0; j < c; j++) {
            int blocks_row_item = stoi(blocks_row_temp[j]);

            blocks[i][j] = blocks_row_item;
        }
    }

    int result = oilWell(blocks);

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
