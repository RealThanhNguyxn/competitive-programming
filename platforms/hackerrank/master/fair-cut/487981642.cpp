#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'fairCut' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. INTEGER_ARRAY arr
 */

long long fairCut(int k, vector<int> arr) {
    int n = (int)arr.size();
    sort(arr.begin(), arr.end());
    const long long INF = (long long)4e18;
    vector<long long> dp(k + 1, INF);
    dp[0] = 0;
    for (int p = 0; p < n; p++) {
        vector<long long> ndp(k + 1, INF);
        for (int j = 0; j <= k; j++) {
            if (dp[j] == INF) {
                continue;
            }
            long long addJ = (long long)arr[p] * (2 * j - k);
            ndp[j] = min(ndp[j], dp[j] + addJ);
            if (j < k) {
                long long addI = (long long)arr[p] * (2 * (p - j) - (n - k));
                ndp[j + 1] = min(ndp[j + 1], dp[j] + addI);
            }
        }
        dp = ndp;
    }
    return dp[k];
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    string arr_temp_temp;
    getline(cin, arr_temp_temp);

    vector<string> arr_temp = split(rtrim(arr_temp_temp));

    vector<int> arr(n);

    for (int i = 0; i < n; i++) {
        int arr_item = stoi(arr_temp[i]);

        arr[i] = arr_item;
    }

    long long result = fairCut(k, arr);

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
