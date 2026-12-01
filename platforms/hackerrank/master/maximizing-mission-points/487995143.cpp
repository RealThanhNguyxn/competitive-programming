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

    int d_lat = stoi(first_multiple_input[1]);

    int d_long = stoi(first_multiple_input[2]);

    for (int n_itr = 0; n_itr < n; n_itr++) {
        string second_multiple_input_temp;
        getline(cin, second_multiple_input_temp);

        vector<string> second_multiple_input = split(rtrim(second_multiple_input_temp));

        int latitude = stoi(second_multiple_input[0]);

        int longitude = stoi(second_multiple_input[1]);

        int height = stoi(second_multiple_input[2]);

        int points = stoi(second_multiple_input[3]);

        static vector<array<int, 4>> cities;
        cities.push_back({latitude, longitude, height, points});
        if (n_itr == n - 1) {
            sort(cities.begin(), cities.end(), [](const array<int, 4> &a, const array<int, 4> &b) {
                return a[2] < b[2];
            });
            vector<int> allLat(n);
            vector<int> allLong(n);
            for (int i = 0; i < n; i++) {
                allLat[i] = cities[i][0];
                allLong[i] = cities[i][1];
            }
            sort(allLat.begin(), allLat.end());
            sort(allLong.begin(), allLong.end());
            vector<int> latIdx(n);
            vector<int> longIdx(n);
            vector<int> latLIdx(n);
            vector<int> latRIdx(n);
            vector<int> longLIdx(n);
            vector<int> longRIdx(n);
            vector<long long> dp(n);
            for (int i = 0; i < n; i++) {
                int lat = cities[i][0];
                int lon = cities[i][1];
                latIdx[i] = lower_bound(allLat.begin(), allLat.end(), lat) - allLat.begin();
                longIdx[i] = lower_bound(allLong.begin(), allLong.end(), lon) - allLong.begin();
                latLIdx[i] = lower_bound(allLat.begin(), allLat.end(), lat - d_lat) - allLat.begin();
                latRIdx[i] = upper_bound(allLat.begin(), allLat.end(), lat + d_lat) - allLat.begin() - 1;
                longLIdx[i] = lower_bound(allLong.begin(), allLong.end(), lon - d_long) - allLong.begin();
                longRIdx[i] = upper_bound(allLong.begin(), allLong.end(), lon + d_long) - allLong.begin() - 1;
                dp[i] = cities[i][3];
            }
            const long long NEG = -(1LL << 60);
            int SZ = 1;
            while (SZ < n) {
                SZ <<= 1;
            }
            vector<long long> seg(2 * SZ, NEG);
            function<void(int, int)> cdq = [&](int l, int r) {
                if (l >= r) {
                    return;
                }
                int mid = (l + r) / 2;
                cdq(l, mid);
                vector<int> src;
                vector<int> qry;
                for (int i = l; i <= mid; i++) {
                    src.push_back(i);
                }
                for (int i = mid + 1; i <= r; i++) {
                    qry.push_back(i);
                }
                sort(src.begin(), src.end(), [&](int a, int b) {
                    return latIdx[a] < latIdx[b];
                });
                sort(qry.begin(), qry.end(), [&](int a, int b) {
                    return latIdx[a] < latIdx[b];
                });
                int addPtr = 0;
                int remPtr = 0;
                int ssz = (int)src.size();
                for (int qi = 0; qi < (int)qry.size(); qi++) {
                    int q = qry[qi];
                    while (addPtr < ssz && latIdx[src[addPtr]] <= latRIdx[q]) {
                        int s = src[addPtr];
                        int idx = longIdx[s] + SZ;
                        seg[idx] = dp[s];
                        idx >>= 1;
                        while (idx >= 1) {
                            seg[idx] = max(seg[2 * idx], seg[2 * idx + 1]);
                            idx >>= 1;
                        }
                        addPtr++;
                    }
                    while (remPtr < addPtr && latIdx[src[remPtr]] < latLIdx[q]) {
                        int s = src[remPtr];
                        int idx = longIdx[s] + SZ;
                        seg[idx] = NEG;
                        idx >>= 1;
                        while (idx >= 1) {
                            seg[idx] = max(seg[2 * idx], seg[2 * idx + 1]);
                            idx >>= 1;
                        }
                        remPtr++;
                    }
                    int a = longLIdx[q] + SZ;
                    int b = longRIdx[q] + SZ;
                    long long best = NEG;
                    while (a <= b) {
                        if (a % 2 == 1) {
                            best = max(best, seg[a]);
                            a++;
                        }
                        if (b % 2 == 0) {
                            best = max(best, seg[b]);
                            b--;
                        }
                        a >>= 1;
                        b >>= 1;
                    }
                    if (best != NEG) {
                        dp[q] = max(dp[q], (long long)cities[q][3] + best);
                    }
                }
                while (remPtr < addPtr) {
                    int s = src[remPtr];
                    int idx = longIdx[s] + SZ;
                    seg[idx] = NEG;
                    idx >>= 1;
                    while (idx >= 1) {
                        seg[idx] = max(seg[2 * idx], seg[2 * idx + 1]);
                        idx >>= 1;
                    }
                    remPtr++;
                }
                cdq(mid + 1, r);
            };
            cdq(0, n - 1);
            long long answer = 0;
            for (int i = 0; i < n; i++) {
                answer = max(answer, dp[i]);
            }
            cout << answer << "\n";
        }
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
