#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'vimWar' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. STRING_ARRAY skills
 *  2. STRING requirement
 */

int vimWar(vector<string> skills, string requirement) {
    const long long MOD = 1000000007LL;
    int n = (int)skills.size();
    int m = 0;
    int req = 0;
    for (int j = 0; j < (int)requirement.size(); j++) {
        char ch = requirement[j];
        if (ch == '0' || ch == '1') {
            if (ch == '1') {
                req |= (1 << m);
            }
            m++;
        }
    }
    int size = 1 << m;
    vector<int> f(size, 0);
    for (int i = 0; i < n; i++) {
        int mask = 0;
        int bit = 0;
        for (int j = 0; j < (int)skills[i].size() && bit < m; j++) {
            char ch = skills[i][j];
            if (ch == '0' || ch == '1') {
                if (ch == '1') {
                    mask |= (1 << bit);
                }
                bit++;
            }
        }
        if ((mask & ~req) == 0) {
            f[mask]++;
        }
    }
    for (int j = 0; j < m; j++) {
        for (int mask = 0; mask < size; mask++) {
            if (mask & (1 << j)) {
                f[mask] += f[mask ^ (1 << j)];
            }
        }
    }
    vector<long long> pow2(n + 1, 1);
    for (int i = 1; i <= n; i++) {
        pow2[i] = pow2[i - 1] * 2 % MOD;
    }
    int reqBits = __builtin_popcount((unsigned)req);
    long long ans = 0;
    for (int s = req; ; s = (s - 1) & req) {
        int bits = __builtin_popcount((unsigned)s);
        long long term = pow2[f[s]];
        if ((reqBits - bits) % 2 == 0) {
            ans += term;
        } else {
            ans -= term;
        }
        if (s == 0) {
            break;
        }
    }
    if (req == 0) {
        ans -= 1;
    }
    ans %= MOD;
    if (ans < 0) {
        ans += MOD;
    }
    return (int)ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    vector<string> skills(n);

    for (int i = 0; i < n; i++) {
        string skills_item;
        getline(cin, skills_item);

        skills[i] = skills_item;
    }

    string requirement;
    getline(cin, requirement);

    int result = vimWar(skills, requirement);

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
