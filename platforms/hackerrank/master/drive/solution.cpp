#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'drive' function below.
 *
   * The function is expected to return an INTEGER.
   * The function accepts following parameters:
   *  1. INTEGER n
   *  2. INTEGER k
   *  3. INTEGER_ARRAY d
   *  4. 2D_INTEGER_ARRAY commuters
   */
  
  long long drive(int n, int k, vector<int> d, vector<vector<int>> commuters) {
    if (n <= 1) {
        return 0;
    }
    vector<long long> T(n, 0);
    vector<long long> w(n, 0);
    long long sumT = 0;
    for (size_t i = 0; i < commuters.size(); i++) {
        long long t = commuters[i][0];
        int s = commuters[i][1] - 1;
        int e = commuters[i][2] - 1;
        sumT += t;
        if (s >= 0 && s < n && t > T[s]) {
            T[s] = t;
        }
        if (e >= 0 && e < n) {
            w[e]++;
        }
    }
    vector<long long> A(n, 0);
    for (int i = 0; i + 1 < n; i++) {
        long long dep = A[i] > T[i] ? A[i] : T[i];
        A[i + 1] = dep + d[i];
    }
    long long baseline = 0;
    for (int i = 0; i < n; i++) {
        baseline += w[i] * A[i];
    }
    baseline -= sumT;
    vector<long long> prefW(n + 1, 0);
    for (int i = 0; i < n; i++) {
        prefW[i + 1] = prefW[i] + w[i];
    }
    vector<long long> slack(n, 0);
    for (int i = 0; i < n; i++) {
        slack[i] = A[i] - T[i];
    }
    int LOG = 1;
    while ((1 << LOG) <= n) {
        LOG++;
    }
    vector<vector<int>> st(LOG, vector<int>(n, 0));
    for (int i = 0; i < n; i++) {
        st[0][i] = i;
    }
    for (int j = 1; j < LOG; j++) {
        for (int i = 0; i + (1 << j) <= n; i++) {
            int x = st[j - 1][i];
            int y = st[j - 1][i + (1 << (j - 1))];
            st[j][i] = slack[x] <= slack[y] ? x : y;
        }
    }
    vector<int> lg(n + 1, 0);
    for (int i = 2; i <= n; i++) {
        lg[i] = lg[i / 2] + 1;
    }
    struct Node {
        long long benefit;
        int L;
        int R;
        int cur;
        long long saveBeforeCur;
        long long offset;
        int remTravel;
        bool operator<(Node const& other) const {
            return benefit < other.benefit;
        }
    };
    auto benefitOf = [&](int cur, int R) -> long long {
        if (cur >= R) {
            return 0;
        }
        return prefW[R + 1] - prefW[cur + 1];
    };
    priority_queue<Node> pq;
    int start = 0;
    while (start < n - 1) {
        int r = start + 1;
        while (r < n - 1 && A[r] > T[r]) {
            r++;
        }
        Node nd;
        nd.L = start;
        nd.R = r;
        nd.cur = start;
        nd.saveBeforeCur = 0;
        nd.offset = 0;
        nd.remTravel = d[start];
        nd.benefit = benefitOf(nd.cur, nd.R);
        if (nd.benefit > 0) {
            pq.push(nd);
        }
        start = r;
    }
    long long remainingK = k;
    long long totalBenefit = 0;
    while (!pq.empty() && remainingK > 0) {
        Node nd = pq.top();
        pq.pop();
        if (nd.benefit == 0) {
            break;
        }
        long long minSlackRemain = (long long)4e18;
        int tStar = -1;
        if (nd.cur + 1 <= nd.R - 1) {
            int l = nd.cur + 1;
            int r = nd.R - 1;
            int j = lg[r - l + 1];
            int x = st[j][l];
            int y = st[j][r - (1 << j) + 1];
            tStar = slack[x] <= slack[y] ? x : y;
            minSlackRemain = slack[tStar] - nd.offset - nd.saveBeforeCur;
            if (minSlackRemain < 0) {
                minSlackRemain = 0;
            }
        }
        if (minSlackRemain == 0 && tStar != -1) {
            Node right;
            right.L = tStar;
            right.R = nd.R;
            right.cur = tStar;
            right.saveBeforeCur = 0;
            right.offset = slack[tStar];
            right.remTravel = tStar < n - 1 ? d[tStar] : 0;
            right.benefit = benefitOf(right.cur, right.R);
            nd.R = tStar;
            nd.benefit = benefitOf(nd.cur, nd.R);
            if (nd.cur < nd.R && nd.benefit > 0) {
                pq.push(nd);
            }
            if (right.cur < right.R && right.benefit > 0) {
                pq.push(right);
            }
            continue;
        }
        long long batch = nd.remTravel < minSlackRemain ? nd.remTravel : minSlackRemain;
        long long take = batch < remainingK ? batch : remainingK;
        totalBenefit += take * nd.benefit;
        remainingK -= take;
        if (take < batch) {
            break;
        }
        nd.saveBeforeCur += batch;
        nd.remTravel -= (int)batch;
        bool split = (batch == minSlackRemain && tStar != -1);
        bool exhausted = (nd.remTravel == 0);
        if (split) {
            Node right;
            right.L = tStar;
            right.R = nd.R;
            right.cur = tStar;
            right.saveBeforeCur = 0;
            right.offset = slack[tStar];
            right.remTravel = tStar < n - 1 ? d[tStar] : 0;
            right.benefit = benefitOf(right.cur, right.R);
            nd.R = tStar;
            if (exhausted) {
                nd.cur++;
                nd.remTravel = nd.cur < n - 1 ? d[nd.cur] : 0;
            }
            nd.benefit = benefitOf(nd.cur, nd.R);
            if (nd.cur < nd.R && nd.benefit > 0) {
                pq.push(nd);
            }
            if (right.cur < right.R && right.benefit > 0) {
                pq.push(right);
            }
        } else {
            nd.cur++;
            nd.remTravel = nd.cur < n - 1 ? d[nd.cur] : 0;
            nd.benefit = benefitOf(nd.cur, nd.R);
            if (nd.cur < nd.R && nd.benefit > 0) {
                pq.push(nd);
            }
        }
    }
    return baseline - totalBenefit;

}

int main() {
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    int k = stoi(first_multiple_input[2]);
    vector<int> d(n - 1);
    for (int i = 0; i < n - 1; i++) {
        cin >> d[i];
    }
    string d_dummy;
    getline(cin, d_dummy);
    vector<vector<int>> commuters(m);

    for (int i = 0; i < m; i++) {
        commuters[i].resize(3);

        string commuters_row_temp_temp;        getline(cin, commuters_row_temp_temp);

        vector<string> commuters_row_temp = split(rtrim(commuters_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int commuters_row_item = stoi(commuters_row_temp[j]);

            commuters[i][j] = commuters_row_item;
        }
    }

    long long result = drive(n, k, d, commuters);

    fout << result << "\n";

    fout.close();    return 0;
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
