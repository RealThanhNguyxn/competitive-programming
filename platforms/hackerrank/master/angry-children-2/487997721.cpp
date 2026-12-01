#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'angryChildren' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. INTEGER_ARRAY packets
 */

long angryChildren(int k, vector<int> packets) {
    sort(packets.begin(), packets.end());
    int n = (int)packets.size();
    vector<long long> pref(n + 1, 0);
    vector<__int128> prefW(n + 1, 0);
    for (int i = 0; i < n; i++) {
        pref[i + 1] = pref[i] + packets[i];
        prefW[i + 1] = prefW[i] + (__int128)i * packets[i];
    }
    __int128 best = -1;
    for (int i = 0; i + k <= n; i++) {
        __int128 sumA = pref[i + k] - pref[i];
        __int128 sumW = prefW[i + k] - prefW[i];
        __int128 cur = 2 * sumW - (__int128)(2 * i + k - 1) * sumA;
        if (best < 0 || cur < best) {
            best = cur;
        }
    }
    return (long)best;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string k_temp;
    getline(cin, k_temp);

    int k = stoi(ltrim(rtrim(k_temp)));

    vector<int> packets(n);

    for (int i = 0; i < n; i++) {
        string packets_item_temp;
        getline(cin, packets_item_temp);

        int packets_item = stoi(ltrim(rtrim(packets_item_temp)));

        packets[i] = packets_item;
    }

    long result = angryChildren(k, packets);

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
