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
 *  1. INTEGER v
 *  2. 2D_INTEGER_ARRAY ships
 *  3. 2D_INTEGER_ARRAY queries
 */

vector<int> solve(int v, vector<vector<int>> ships, vector<vector<int>> queries) {
    (void)v;
    int n = (int)ships.size();
    int q = (int)queries.size();
    vector<int> ans(q, 0);
    vector<pair<int, int>> sortedShips;
    sortedShips.reserve(n);
    for (int i = 0; i < n; ++i) {
        sortedShips.push_back(make_pair(ships[i][1], ships[i][2]));
    }
    sort(sortedShips.begin(), sortedShips.end());
    vector<int> sortedY(n);
    vector<int> sortedF(n);
    for (int i = 0; i < n; ++i) {
        sortedY[i] = sortedShips[i].first;
        sortedF[i] = sortedShips[i].second;
    }
    vector<int> allF = sortedF;
    sort(allF.begin(), allF.end());
    allF.erase(unique(allF.begin(), allF.end()), allF.end());
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        a[i] = (int)(lower_bound(allF.begin(), allF.end(), sortedF[i]) - allF.begin());
    }
    struct Query {
        int l;
        int r;
        int idx;
    };
    vector<Query> qs;
    qs.reserve(q);
    for (int i = 0; i < q; ++i) {
        int yu = queries[i][0];
        int yd = queries[i][1];
        int l = (int)(lower_bound(sortedY.begin(), sortedY.end(), yd) - sortedY.begin());
        int r = (int)(upper_bound(sortedY.begin(), sortedY.end(), yu) - sortedY.begin()) - 1;
        if (l > r || l >= n || r < 0) {
            ans[i] = 0;
        } else {
            Query qq;
            qq.l = l;
            qq.r = r;
            qq.idx = i;
            qs.push_back(qq);
        }
    }
    int blockSize = 350;
    sort(qs.begin(), qs.end(), [&](const Query& A, const Query& B) {
        int blockA = A.l / blockSize;
        int blockB = B.l / blockSize;
        if (blockA != blockB) {
            return blockA < blockB;
        }
        if (blockA % 2 == 1) {
            return A.r > B.r;
        }
        return A.r < B.r;
    });
    vector<int> cntVal((int)allF.size(), 0);
    vector<int> cntFreq(n + 2, 0);
    cntFreq[0] = (int)allF.size();
    int curMax = 0;
    int curL = 0;
    int curR = -1;
    auto addPos = [&](int pos) {
        int val = a[pos];
        int old = cntVal[val];
        cntFreq[old]--;
        cntVal[val] = old + 1;
        cntFreq[old + 1]++;
        if (old + 1 > curMax) {
            curMax = old + 1;
        }
    };
    auto removePos = [&](int pos) {
        int val = a[pos];
        int old = cntVal[val];
        cntFreq[old]--;
        cntVal[val] = old - 1;
        cntFreq[old - 1]++;
        if (curMax > 0 && cntFreq[curMax] == 0) {
            curMax--;
        }
    };
    for (Query qq : qs) {
        while (curL > qq.l) {
            curL--;
            addPos(curL);
        }
        while (curR < qq.r) {
            curR++;
            addPos(curR);
        }
        while (curL < qq.l) {
            removePos(curL);
            curL++;
        }
        while (curR > qq.r) {
            removePos(curR);
            curR--;
        }
        ans[qq.idx] = curMax;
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

    int q = stoi(first_multiple_input[1]);

    int v = stoi(first_multiple_input[2]);

    vector<vector<int>> ships(n);

    for (int i = 0; i < n; i++) {
        ships[i].resize(3);

        string ships_row_temp_temp;
        getline(cin, ships_row_temp_temp);

        vector<string> ships_row_temp = split(rtrim(ships_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int ships_row_item = stoi(ships_row_temp[j]);

            ships[i][j] = ships_row_item;
        }
    }

    vector<vector<int>> queries(q);

    for (int i = 0; i < q; i++) {
        queries[i].resize(3);

        string queries_row_temp_temp;
        getline(cin, queries_row_temp_temp);

        vector<string> queries_row_temp = split(rtrim(queries_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int queries_row_item = stoi(queries_row_temp[j]);

            queries[i][j] = queries_row_item;
        }
    }

    vector<int> result = solve(v, ships, queries);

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
