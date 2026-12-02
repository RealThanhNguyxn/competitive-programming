#include <bits/stdc++.h>

using namespace std;

vector<string> split_string(string);



int main()
{
    int g;
    cin >> g;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int g_itr = 0; g_itr < g; g_itr++) {
        string nms_temp;
        getline(cin, nms_temp);

        vector<string> nms = split_string(nms_temp);

        long long n = stoll(nms[0]);

        long long m = stoll(nms[1]);

        long long s = stoll(nms[2]);

        long long K = m - n + 1;
        long long E = s - n + 1;
        __int128 total = (__int128)s;
        if (K > 0) {
            __int128 fPrev = (__int128)(n - 2) * (n - 3) / 2;
            if ((__int128)K <= fPrev) {
                total += (__int128)K;
            } else {
                __int128 fAll = (__int128)(n - 1) * (n - 2) / 2;
                long long missing = (long long)(fAll - (__int128)K);
                long long r0 = (long long)((__int128)K - fPrev);
                if (2 * missing >= n - 1) {
                    total += (__int128)K + (__int128)E * r0;
                } else {
                    long long denom = n - 1;
                    long long a = E / denom;
                    long long rem = E % denom;
                    __int128 extraB2 = (__int128)a * K + (__int128)rem * r0;
                    __int128 extraB1 = (__int128)a * K;
                    if (rem > 0) {
                        long long X = n - rem;
                        __int128 fX = (__int128)(X - 1) * (X - 2) / 2;
                        extraB1 += (__int128)K - fX;
                    }
                    __int128 extra = extraB1 < extraB2 ? extraB1 : extraB2;
                    total += (__int128)K + extra;
                }
            }
        }
        if (false) {            long long denom = n - 1;
            long long qq = E / denom;
            long long rem = E % denom;
            total += (__int128)K * (qq + 1);
            if (rem > 0) {
                long long X = n - rem;
                __int128 A = (__int128)(X - 1) * (X - 2) / 2;
                if ((__int128)K > A) {
                    total += (__int128)K - A;
                }
            }
        }
        string out;
        __int128 tmp = total;
        if (tmp == 0) {
            out = "0";
        } else {
            string rev;
            while (tmp > 0) {
                int digit = (int)(tmp % 10);
                rev.push_back(char('0' + digit));
                tmp /= 10;
            }
            out.assign(rev.rbegin(), rev.rend());
        }
        cout << out << '\n';
    }

    return 0;}

vector<string> split_string(string input_string) {
    string::iterator new_end = unique(input_string.begin(), input_string.end(), [] (const char &x, const char &y) {
        return x == y and x == ' ';
    });

    input_string.erase(new_end, input_string.end());

    while (input_string[input_string.length() - 1] == ' ') {
        input_string.pop_back();
    }

    vector<string> splits;
    char delimiter = ' ';

    size_t i = 0;
    size_t pos = input_string.find(delimiter);

    while (pos != string::npos) {
        splits.push_back(input_string.substr(i, pos - i));

        i = pos + 1;
        pos = input_string.find(delimiter, i);
    }

    splits.push_back(input_string.substr(i, min(pos, input_string.length()) - i + 1));

    return splits;
}
