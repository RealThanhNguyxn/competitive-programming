#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'permutationGame' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts INTEGER_ARRAY arr as parameter.
 */

string permutationGame(vector<int> arr) {
    int n = arr.size();
    int total = 1 << n;
    vector<char> increasing(total, 0);
    for (int mask = 0; mask < total; mask++) {
        bool ok = true;
        int prev = 0;
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                if (arr[i] < prev) {
                    ok = false;
                    break;
                }
                prev = arr[i];
            }
        }
        increasing[mask] = ok;
    }
    vector<char> win(total, 0);
    vector<vector<int>> byPop(n + 1);
    for (int mask = 0; mask < total; mask++) {
        byPop[__builtin_popcount(mask)].push_back(mask);
    }
    for (int pc = 2; pc <= n; pc++) {
        for (int idx = 0; idx < (int)byPop[pc].size(); idx++) {
            int mask = byPop[pc][idx];
            bool w = false;
            for (int i = 0; i < n; i++) {
                if (mask & (1 << i)) {
                    int nmask = mask ^ (1 << i);
                    if (increasing[nmask] || !win[nmask]) {
                        w = true;
                        break;
                    }
                }
            }
            win[mask] = w;
        }
    }
    if (win[total - 1]) {
        return "Alice";
    }
    return "Bob";
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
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

        string result = permutationGame(arr);

        fout << result << "\n";
    }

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
