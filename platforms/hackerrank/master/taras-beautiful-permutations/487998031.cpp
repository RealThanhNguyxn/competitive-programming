#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'beautifulPermutations' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY arr as parameter.
 */

int beautifulPermutations(vector<int> arr) {
    const long long MOD = 1000000007LL;
    const int MAXF = 10000;
    static vector<long long> fact;
    static vector<long long> invFact;
    static vector<long long> powInv2;
    static bool built = false;
    if (!built) {
        built = true;
        fact.assign(MAXF + 1, 1);
        for (int i = 1; i <= MAXF; i++) {
            fact[i] = fact[i - 1] * i % MOD;
        }
        invFact.assign(MAXF + 1, 1);
        long long base = fact[MAXF];
        long long exp = MOD - 2;
        long long pw = 1;
        while (exp > 0) {
            if (exp & 1) {
                pw = pw * base % MOD;
            }
            base = base * base % MOD;
            exp >>= 1;
        }
        invFact[MAXF] = pw;
        for (int i = MAXF; i > 0; i--) {
            invFact[i - 1] = invFact[i] * i % MOD;
        }
        powInv2.assign(MAXF + 1, 1);
        long long inv2 = (MOD + 1) / 2;
        for (int i = 1; i <= MAXF; i++) {
            powInv2[i] = powInv2[i - 1] * inv2 % MOD;
        }
    }
    int n = (int)arr.size();
    sort(arr.begin(), arr.end());
    int d = 0;
    for (int i = 0; i < n; i++) {
        if (i + 1 < n && arr[i + 1] == arr[i]) {
            d++;
            i++;
        }
    }
    long long ans = 0;
    for (int k = 0; k <= d; k++) {
        long long comb = fact[d] * invFact[k] % MOD * invFact[d - k] % MOD;
        long long term = comb * fact[n - k] % MOD * powInv2[d - k] % MOD;
        if (k % 2 == 0) {
            ans += term;
        } else {
            ans -= term;
        }
        ans %= MOD;
    }
    if (ans < 0) {
        ans += MOD;
    }
    return (int)ans;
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

        int result = beautifulPermutations(arr);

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
