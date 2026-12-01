#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'hexagonalGrid' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. STRING a
 *  2. STRING b
 */

string hexagonalGrid(string a, string b) {
    int n = (int)a.size();
    vector<int> blocked(n, 0);
    for (int i = 0; i < n; i++) {
        int m = 0;
        if (a[i] == '1') {
            m |= 1;
        }
        if (b[i] == '1') {
            m |= 2;
        }
        blocked[i] = m;
    }
    vector<int> dp(4, 0);
    vector<int> ndp(4, 0);
    dp[0] = 1;
    for (int i = 0; i < n; i++) {
        fill(ndp.begin(), ndp.end(), 0);
        for (int in = 0; in < 4; in++) {
            if (!dp[in]) {
                continue;
            }
            if (in & blocked[i]) {
                continue;
            }
            int cur0 = in | blocked[i];
            vector<pair<int, int>> st;
            st.push_back(make_pair(cur0, 0));
            while (!st.empty()) {
                pair<int, int> top = st.back();
                st.pop_back();
                int cur = top.first;
                int out = top.second;
                if (cur == 3) {
                    ndp[out] = 1;
                    continue;
                }
                if ((cur & 1) == 0) {
                    if ((cur & 2) == 0) {
                        st.push_back(make_pair(cur | 3, out));
                    }
                    if ((out & 1) == 0) {
                        st.push_back(make_pair(cur | 1, out | 1));
                    }
                } else if ((cur & 2) == 0) {
                    if ((out & 2) == 0) {
                        st.push_back(make_pair(cur | 2, out | 2));
                    }
                    if ((out & 1) == 0) {
                        st.push_back(make_pair(cur | 2, out | 1));
                    }
                }
            }
        }
        dp = ndp;
    }
    if (dp[0]) {
        return "YES";
    }
    return "NO";
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        string a;
        getline(cin, a);

        string b;
        getline(cin, b);

        string result = hexagonalGrid(a, b);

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
