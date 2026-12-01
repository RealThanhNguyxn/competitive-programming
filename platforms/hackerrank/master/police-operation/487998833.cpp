#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'policeOperation' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER h
 *  2. INTEGER_ARRAY criminals
 */

long policeOperation(int h, vector<int> criminals) {
    int n = (int)criminals.size();
    if (n == 0) {
        return 0;
    }
    vector<long long> dp(n + 1, 0);
    deque<pair<long long, long long>> hull;
    auto evalLine = [&](pair<long long, long long> line, long long x) -> long long {
        return line.first * x + line.second;
    };
    auto isBad = [&](pair<long long, long long> l1, pair<long long, long long> l2, pair<long long, long long> l3) -> bool {
        __int128 left = (__int128)(l3.second - l1.second) * (l1.first - l2.first);
        __int128 right = (__int128)(l2.second - l1.second) * (l1.first - l3.first);
        return left <= right;
    };
    hull.push_back(make_pair(-2LL * criminals[0], (long long)criminals[0] * criminals[0]));
    for (int i = 1; i <= n; i++) {
        long long x = criminals[i - 1];
        while (hull.size() >= 2 && evalLine(hull[0], x) >= evalLine(hull[1], x)) {
            hull.pop_front();
        }
        dp[i] = (long long)h + x * x + evalLine(hull[0], x);
        if (i < n) {
            long long xj = criminals[i];
            pair<long long, long long> newLine = make_pair(-2LL * xj, dp[i] + xj * xj);
            while (hull.size() >= 2 && isBad(hull[hull.size() - 2], hull[hull.size() - 1], newLine)) {
                hull.pop_back();
            }
            hull.push_back(newLine);
        }
    }
    return dp[n];
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int h = stoi(first_multiple_input[1]);

    string criminals_temp_temp;
    getline(cin, criminals_temp_temp);

    vector<string> criminals_temp = split(rtrim(criminals_temp_temp));

    vector<int> criminals(n);

    for (int i = 0; i < n; i++) {
        int criminals_item = stoi(criminals_temp[i]);

        criminals[i] = criminals_item;
    }

    long result = policeOperation(h, criminals);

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
