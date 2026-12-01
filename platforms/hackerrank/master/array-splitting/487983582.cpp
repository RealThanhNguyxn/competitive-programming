#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'arraySplitting' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY arr as parameter.
 */

int arraySplitting(vector<int> arr) {
    int n = (int)arr.size();
    if (n <= 1) {
        return 0;
    }
    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; i++) {
        pref[i + 1] = pref[i] + arr[i];
    }
    unordered_map<long long, int> memo;
    function<int(int, int)> solve = [&](int l, int r) -> int {
        if (l >= r) {
            return 0;
        }
        long long key = ((long long)l << 32) | (unsigned int)r;
        auto it = memo.find(key);
        if (it != memo.end()) {
            return it->second;
        }
        long long total = pref[r + 1] - pref[l];
        int ans = 0;
        if (total == 0) {
            ans = r - l;
        } else if (total % 2 == 0) {
            long long target = pref[l] + total / 2;
            int first = (int)(lower_bound(pref.begin() + l + 1, pref.begin() + r + 1, target) - pref.begin());
            if (first <= r && pref[first] == target) {
                int last = (int)(upper_bound(pref.begin() + l + 1, pref.begin() + r + 1, target) - pref.begin()) - 1;
                int best = max(solve(l, first - 1), solve(first, r));
                best = max(best, max(solve(l, last - 1), solve(last, r)));
                ans = 1 + best;
            }
        }
        memo[key] = ans;
        return ans;
    };
    return solve(0, n - 1);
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

        int result = arraySplitting(arr);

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
