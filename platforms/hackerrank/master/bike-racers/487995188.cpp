#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'bikeRacers' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. 2D_INTEGER_ARRAY bikers
 *  2. 2D_INTEGER_ARRAY bikes
 */

long bikeRacers(vector<vector<int>> bikers, vector<vector<int>> bikes, int k) {
    int n = bikers.size();
    int m = bikes.size();
    vector<vector<long long>> dist(n, vector<long long>(m));
    vector<long long> all;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            long long dx = (long long)bikers[i][0] - bikes[j][0];
            long long dy = (long long)bikers[i][1] - bikes[j][1];
            dist[i][j] = dx * dx + dy * dy;
            all.push_back(dist[i][j]);
        }
    }
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    int lo = 0;
    int hi = (int)all.size() - 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        long long limit = all[mid];
        vector<vector<int>> adj(n);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (dist[i][j] <= limit) {
                    adj[i].push_back(j);
                }
            }
        }
        vector<int> matchBike(m, -1);
        int matched = 0;
        for (int i = 0; i < n && matched < k; i++) {
            vector<int> seen(m, 0);
            function<bool(int)> dfs = [&](int u) {
                for (int v : adj[u]) {
                    if (seen[v]) {
                        continue;
                    }
                    seen[v] = 1;
                    if (matchBike[v] == -1 || dfs(matchBike[v])) {
                        matchBike[v] = u;
                        return true;
                    }
                }
                return false;
            };
            if (dfs(i)) {
                matched++;
            }
        }
        if (matched >= k) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    return all[lo];
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    int k = stoi(first_multiple_input[2]);

    vector<vector<int>> bikers(n);

    for (int i = 0; i < n; i++) {
        bikers[i].resize(2);

        string bikers_row_temp_temp;
        getline(cin, bikers_row_temp_temp);

        vector<string> bikers_row_temp = split(rtrim(bikers_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int bikers_row_item = stoi(bikers_row_temp[j]);

            bikers[i][j] = bikers_row_item;
        }
    }

    vector<vector<int>> bikes(m);

    for (int i = 0; i < m; i++) {
        bikes[i].resize(2);

        string bikes_row_temp_temp;
        getline(cin, bikes_row_temp_temp);

        vector<string> bikes_row_temp = split(rtrim(bikes_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int bikes_row_item = stoi(bikes_row_temp[j]);

            bikes[i][j] = bikes_row_item;
        }
    }

    long result = bikeRacers(bikers, bikes, k);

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
