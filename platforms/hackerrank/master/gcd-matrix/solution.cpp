#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);



int main()
{
    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    int q = stoi(first_multiple_input[2]);

    string a_temp_temp;
    getline(cin, a_temp_temp);

    vector<string> a_temp = split(rtrim(a_temp_temp));

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        int a_item = stoi(a_temp[i]);

        a[i] = a_item;
    }

    string b_temp_temp;
    getline(cin, b_temp_temp);

    vector<string> b_temp = split(rtrim(b_temp_temp));

    vector<int> b(m);

    for (int i = 0; i < m; i++) {
        int b_item = stoi(b_temp[i]);

        b[i] = b_item;
    }

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string second_multiple_input_temp;
        getline(cin, second_multiple_input_temp);

        vector<string> second_multiple_input = split(rtrim(second_multiple_input_temp));

        int r1 = stoi(second_multiple_input[0]);

        int c1 = stoi(second_multiple_input[1]);

        int r2 = stoi(second_multiple_input[2]);

        int c2 = stoi(second_multiple_input[3]);

        int lo1 = min(r1, r2);
        int hi1 = max(r1, r2);
        int lo2 = min(c1, c2);
        int hi2 = max(c1, c2);
        const int MAXV = 100000;
        vector<int> freqA(MAXV + 1, 0);
        vector<int> freqB(MAXV + 1, 0);
        for (int i = lo1; i <= hi1; i++) {
            freqA[a[i]]++;
        }
        for (int j = lo2; j <= hi2; j++) {
            freqB[b[j]]++;
        }
        vector<long long> F(MAXV + 1, 0);
        for (int t = 1; t <= MAXV; t++) {
            long long cntA = 0;
            long long cntB = 0;
            for (int multiple = t; multiple <= MAXV; multiple += t) {
                cntA += freqA[multiple];
                cntB += freqB[multiple];
            }
            F[t] = cntA * cntB;
        }
        vector<long long> G = F;
        for (int d = MAXV; d >= 1; d--) {
            for (int multiple = 2 * d; multiple <= MAXV; multiple += d) {
                G[d] -= G[multiple];
            }
        }
        int ans = 0;
        for (int d = 1; d <= MAXV; d++) {
            if (G[d] > 0) {
                ans++;
            }
        }
        cout << ans << "\n";
    }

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
