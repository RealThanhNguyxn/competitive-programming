#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'iterateIt' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY a as parameter.
 */

int iterateIt(vector<int> a) {
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    vector<int> S = a;
    long long rep = 0;
    auto fft = [&](vector<complex<double>> &f, bool invert) {
        int n = (int)f.size();
        for (int i = 1, j = 0; i < n; i++) {
            int bit = n >> 1;
            for (; j & bit; bit >>= 1) {
                j ^= bit;
            }
            j ^= bit;
            if (i < j) {
                swap(f[i], f[j]);
            }
        }
        for (int len = 2; len <= n; len <<= 1) {
            double ang = 2 * acos(-1.0) / len * (invert ? -1 : 1);
            complex<double> wlen(cos(ang), sin(ang));
            for (int i = 0; i < n; i += len) {
                complex<double> w(1);
                for (int j = 0; j < len / 2; j++) {
                    complex<double> u = f[i + j];
                    complex<double> v = f[i + j + len / 2] * w;
                    f[i + j] = u + v;
                    f[i + j + len / 2] = u - v;
                    w *= wlen;
                }
            }
        }
        if (invert) {
            for (int i = 0; i < n; i++) {
                f[i] /= n;
            }
        }
    };
    while (true) {
        if (S.size() == 1) {
            rep += 1;
            break;
        }
        int d = S[1] - S[0];
        bool isAP = true;
        for (size_t i = 2; i < S.size(); i++) {
            if (S[i] - S[i - 1] != d) {
                isAP = false;
                break;
            }
        }
        if (isAP) {
            rep += (S.back() - S[0]) / d + 1;
            break;
        }
        vector<int> nxt;
        int Mx = S.back();
        if (S.size() <= 2000) {
            vector<char> present(Mx + 1, 0);
            for (size_t i = 0; i < S.size(); i++) {
                for (size_t j = i + 1; j < S.size(); j++) {
                    present[S[j] - S[i]] = 1;
                }
            }
            for (int v = 1; v <= Mx; v++) {
                if (present[v]) {
                    nxt.push_back(v);
                }
            }
        } else {
            int L = 1;
            while (L < 2 * (Mx + 1)) {
                L <<= 1;
            }
            vector<complex<double>> fa(L), fb(L);
            for (int v : S) {
                fa[v] = 1;
                fb[Mx - v] = 1;
            }
            fft(fa, false);
            fft(fb, false);
            for (int i = 0; i < L; i++) {
                fa[i] *= fb[i];
            }
            fft(fa, true);
            for (int diff = 1; diff <= Mx; diff++) {
                long long cnt = llround(fa[Mx - diff].real());
                if (cnt > 0) {
                    nxt.push_back(diff);
                }
            }
        }
        S.swap(nxt);
        rep += 1;
        if (rep > 100000) {
            return -1;
        }
    }
    return (int)rep;
}

int main(){
    ofstream fout(getenv("OUTPUT_PATH"));

    string a_count_temp;
    getline(cin, a_count_temp);

    int a_count = stoi(ltrim(rtrim(a_count_temp)));

    string a_temp_temp;
    getline(cin, a_temp_temp);

    vector<string> a_temp = split(rtrim(a_temp_temp));

    vector<int> a(a_count);

    for (int i = 0; i < a_count; i++) {
        int a_item = stoi(a_temp[i]);

        a[i] = a_item;
    }

    int result = iterateIt(a);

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
