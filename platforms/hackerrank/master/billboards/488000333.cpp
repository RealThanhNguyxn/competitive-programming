#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'billboards' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. INTEGER_ARRAY revenue
 */

long billboards(int k, vector<int> revenue) {
    int n = (int)revenue.size();
    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; i++) {
        pref[i + 1] = pref[i] + revenue[i];
    }
    vector<long long> dp(n + 1, 0);
    deque<int> dq;
    for (int i = 1; i <= n; i++) {
        int t = i - 1;
        long long gt = (t == 0) ? 0 : dp[t - 1];
        long long val = gt - pref[t];
        while (!dq.empty()) {
            int last = dq.back();
            long long gl = (last == 0) ? 0 : dp[last - 1];
            if (gl - pref[last] <= val) {
                dq.pop_back();
            } else {
                break;
            }
        }
        dq.push_back(t);
        while (!dq.empty() && dq.front() < i - k) {
            dq.pop_front();
        }
        int best = dq.front();
        long long gb = (best == 0) ? 0 : dp[best - 1];
        long long cand = pref[i] + gb - pref[best];
        dp[i] = max(dp[i - 1], cand);
    }
    return (long)dp[n];

}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    vector<int> revenue(n);

    for (int i = 0; i < n; i++) {
        string revenue_item_temp;
        getline(cin, revenue_item_temp);

        int revenue_item = stoi(ltrim(rtrim(revenue_item_temp)));

        revenue[i] = revenue_item;
    }

    long result = billboards(k, revenue);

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
