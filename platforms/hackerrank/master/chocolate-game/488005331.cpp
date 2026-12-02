#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'chocolateGame' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY arr as parameter.
 */

long long chocolateGame(vector<int> arr) {
    int n = (int)arr.size();
    if (n < 2) {
        return 0;
    }
    vector<long long> a(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        a[i] = arr[i - 1];
    }
    vector<long long> diff(n + 1, 0);
    diff[1] = a[1];
    for (int i = 2; i <= n; i++) {
        diff[i] = a[i] - a[i - 1];
    }
    vector<long long> pref0(n + 1, 0);
    vector<long long> pref1(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        pref0[i] = pref0[i - 1];
        pref1[i] = pref1[i - 1];
        if (i % 2 == 0) {
            pref0[i] ^= diff[i];
        } else {
            pref1[i] ^= diff[i];
        }
    }
    unordered_map<long long, long long> cntA0;
    unordered_map<long long, long long> cntA1;
    unordered_map<long long, long long> cntB0;
    unordered_map<long long, long long> cntB1;
    cntA0.reserve(n * 2);
    cntA1.reserve(n * 2);
    cntB0.reserve(n * 2);
    cntB1.reserve(n * 2);
    long long zero = 0;
    for (int r = 1; r <= n; r++) {
        if (r % 2 == 0) {
            long long prefR = pref0[r];
            auto it1 = cntA0.find(prefR);
            if (it1 != cntA0.end()) {
                zero += it1->second;
            }
            auto it2 = cntB0.find(prefR);
            if (it2 != cntB0.end()) {
                zero += it2->second;
            }
            cntA1[pref1[r]]++;
            cntB0[pref0[r] ^ a[r]]++;
        } else {
            long long prefR = pref1[r];
            auto it1 = cntA1.find(prefR);
            if (it1 != cntA1.end()) {
                zero += it1->second;
            }
            auto it2 = cntB1.find(prefR);
            if (it2 != cntB1.end()) {
                zero += it2->second;
            }
            cntA0[pref0[r]]++;
            cntB1[pref1[r] ^ a[r]]++;
        }
    }
    long long total = (long long)n * (n - 1) / 2;
    return total - zero;

}

int main()
{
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

    long long result = chocolateGame(arr);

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
