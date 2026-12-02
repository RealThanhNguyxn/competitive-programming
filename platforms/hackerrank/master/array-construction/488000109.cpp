#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'arrayConstruction' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER s
 *  3. INTEGER k
 */

vector<int> arrayConstruction(int n, int s, int k) {
    vector<vector< bitset<2005> >> suf(n + 1, vector< bitset<2005> >(s + 1));
    suf[n][0].set(0);
    for (int t = n - 1; t >= 0; t--) {
        int u = n - t;
        int w = t * u;
        for (int sum = 0; sum <= s; sum++) {
            suf[t][sum] = suf[t + 1][sum];
            if (sum >= u) {
                suf[t][sum] |= (suf[t][sum - u] << w);
            }
        }
    }
    if (!suf[0][s].test(k)) {
        return vector<int>(1, -1);
    }
    vector<int> d(n, 0);
    int remS = s;
    int remK = k;
    for (int t = 0; t < n; t++) {
        int u = n - t;
        int w = t * u;
        for (int v = 0; v * u <= remS && v * w <= remK; v++) {
            if (suf[t + 1][remS - v * u].test(remK - v * w)) {
                d[t] = v;
                remS -= v * u;
                remK -= v * w;
                break;
            }
        }
    }
    vector<int> a(n, 0);
    int cur = 0;
    for (int i = 0; i < n; i++) {
        cur += d[i];
        a[i] = cur;
    }
    return a;

}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int n = stoi(first_multiple_input[0]);

        int s = stoi(first_multiple_input[1]);

        int k = stoi(first_multiple_input[2]);

        vector<int> result = arrayConstruction(n, s, k);

        for (size_t i = 0; i < result.size(); i++) {
            fout << result[i];

            if (i != result.size() - 1) {
                fout << " ";
            }
        }

        fout << "\n";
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
