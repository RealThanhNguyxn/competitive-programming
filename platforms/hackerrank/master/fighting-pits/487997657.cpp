#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'fightingPits' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER k
 *  2. 2D_INTEGER_ARRAY fighters
 *  3. 2D_INTEGER_ARRAY queries
 */

vector<int> fightingPits(int k, vector<vector<int>> fighters, vector<vector<int>> queries) {
    struct Team {
        vector<pair<int, int>> initG;
        vector<long long> initPref;
        vector<pair<int, int>> addG;
        vector<long long> addPref;
        long long total = 0;
        long long totalAdded = 0;
    };
    vector<Team> teams(k + 1);
    vector<vector<int>> byTeam(k + 1);
    for (size_t i = 0; i < fighters.size(); i++) {
        byTeam[fighters[i][1]].push_back(fighters[i][0]);
    }
    for (int t = 1; t <= k; t++) {
        vector<int> &v = byTeam[t];
        sort(v.begin(), v.end(), greater<int>());
        for (size_t i = 0; i < v.size(); i++) {
            if (!teams[t].initG.empty() && teams[t].initG.back().first == v[i]) {
                teams[t].initG.back().second++;
                teams[t].initPref.back()++;
            } else {
                teams[t].initG.push_back(make_pair(v[i], 1));
                long long prev = teams[t].initPref.empty() ? 0 : teams[t].initPref.back();
                teams[t].initPref.push_back(prev + 1);
            }
        }
        teams[t].total = (long long)v.size();
    }
    auto attackInfo = [&](int team, long long d) -> pair<long long, long long> {
        const Team &tm = teams[team];
        if (d < tm.totalAdded) {
            long long idx = tm.totalAdded - 1 - d;
            int g = (int)(upper_bound(tm.addPref.begin(), tm.addPref.end(), idx) - tm.addPref.begin());
            long long hi = tm.totalAdded - (g > 0 ? tm.addPref[g - 1] : 0) - 1;
            return make_pair((long long)tm.addG[g].first, hi);
        }
        long long d2 = d - tm.totalAdded;
        int g = (int)(upper_bound(tm.initPref.begin(), tm.initPref.end(), d2) - tm.initPref.begin());
        long long hi = tm.totalAdded + tm.initPref[g] - 1;
        return make_pair((long long)tm.initG[g].first, hi);
    };
    vector<int> ans;
    for (size_t qi = 0; qi < queries.size(); qi++) {
        if (queries[qi][0] == 1) {
            int p = queries[qi][1];
            int x = queries[qi][2];
            Team &tm = teams[x];
            if (!tm.addG.empty() && tm.addG.back().first == p) {
                tm.addG.back().second++;
                tm.addPref.back()++;
            } else {
                tm.addG.push_back(make_pair(p, 1));
                long long prev = tm.addPref.empty() ? 0 : tm.addPref.back();
                tm.addPref.push_back(prev + 1);
            }
            tm.total++;
            tm.totalAdded++;
        } else {
            int x = queries[qi][1];
            int y = queries[qi][2];
            long long totalA = teams[x].total;
            long long totalB = teams[y].total;
            long long alpha = 0;
            long long beta = 0;
            int winner = x;
            while (true) {
                pair<long long, long long> ia = attackInfo(x, alpha);
                long long s = ia.first;
                long long hiA = ia.second;
                if (s >= totalB - beta) {
                    winner = x;
                    break;
                }
                pair<long long, long long> ib = attackInfo(y, beta + s);
                long long t = ib.first;
                long long hiB = ib.second;
                long long R = (hiA - alpha) / t + 1;
                R = min(R, (hiB - beta) / s);
                R = min(R, (totalB - 1 - beta) / s);
                R = min(R, (totalA - 1 - alpha) / t);
                if (R >= 1) {
                    alpha += R * t;
                    beta += R * s;
                } else {
                    beta += s;
                    if (t >= totalA - alpha) {
                        winner = y;
                        break;
                    }
                    alpha += t;
                }
            }
            ans.push_back(winner);
        }
    }
    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    int q = stoi(first_multiple_input[2]);

    vector<vector<int>> fighters(n);

    for (int i = 0; i < n; i++) {
        fighters[i].resize(2);

        string fighters_row_temp_temp;
        getline(cin, fighters_row_temp_temp);

        vector<string> fighters_row_temp = split(rtrim(fighters_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int fighters_row_item = stoi(fighters_row_temp[j]);

            fighters[i][j] = fighters_row_item;
        }
    }

    vector<vector<int>> queries(q);

    for (int i = 0; i < q; i++) {
        queries[i].resize(3);

        string queries_row_temp_temp;
        getline(cin, queries_row_temp_temp);

        vector<string> queries_row_temp = split(rtrim(queries_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int queries_row_item = stoi(queries_row_temp[j]);

            queries[i][j] = queries_row_item;
        }
    }

    vector<int> result = fightingPits(k, fighters, queries);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << "\n";
        }
    }

    fout << "\n";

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
