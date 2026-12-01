#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'extremumPermutations' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER_ARRAY a
 *  3. INTEGER_ARRAY b
 */

int extremumPermutations(int n, vector<int> a, vector<int> b) {
    const int MOD = 1000000007;
    vector<int> kind(n + 2, 0);
    for (int i = 0; i < (int)a.size(); i++) {
        kind[a[i]] |= 1;
    }
    for (int i = 0; i < (int)b.size(); i++) {
        kind[b[i]] |= 2;
    }
    vector<int> dir(n + 2, 0);
    for (int i = 1; i < n; i++) {
        bool up = false;
        bool down = false;
        if (kind[i] == 1 || kind[i + 1] == 2) {
            up = true;
        }
        if (kind[i] == 2 || kind[i + 1] == 1) {
            down = true;
        }
        if (kind[i] == 3 || kind[i + 1] == 3) {
            return 0;
        }
        if (up && down) {
            return 0;
        }
        if (up) {
            dir[i] = 1;
        }
        if (down) {
            dir[i] = -1;
        }
    }
    vector<int> f(n + 2, 0);
    vector<int> g(n + 2, 0);
    vector<int> pref(n + 2, 0);
    f[1] = 1;
    for (int i = 2; i <= n; i++) {
        pref[0] = 0;
        for (int r = 1; r <= i - 1; r++) {
            pref[r] = pref[r - 1] + f[r];
            if (pref[r] >= MOD) {
                pref[r] -= MOD;
            }
        }
        long long total = pref[i - 1];
        for (int r = 1; r <= i; r++) {
            if (dir[i - 1] == 1) {
                g[r] = pref[r - 1];
            } else if (dir[i - 1] == -1) {
                long long val = total - pref[r - 1];
                if (val < 0) {
                    val += MOD;
                }
                g[r] = (int)val;
            } else {
                g[r] = (int)total;
            }
        }
        f = g;
        fill(g.begin(), g.end(), 0);
    }
    long long answer = 0;
    for (int r = 1; r <= n; r++) {
        answer += f[r];
    }
    return (int)(answer % MOD);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string nkl_temp;
    getline(cin, nkl_temp);

    vector<string> nkl = split(rtrim(nkl_temp));

    int n = stoi(nkl[0]);

    int k = stoi(nkl[1]);

    int l = stoi(nkl[2]);

    string a_temp_temp;
    getline(cin, a_temp_temp);

    vector<string> a_temp = split(rtrim(a_temp_temp));

    vector<int> a(k);

    for (int i = 0; i < k; i++) {
        int a_item = stoi(a_temp[i]);

        a[i] = a_item;
    }

    string b_temp_temp;
    getline(cin, b_temp_temp);

    vector<string> b_temp = split(rtrim(b_temp_temp));

    vector<int> b(l);

    for (int i = 0; i < l; i++) {
        int b_item = stoi(b_temp[i]);

        b[i] = b_item;
    }

    int result = extremumPermutations(n, a, b);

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
