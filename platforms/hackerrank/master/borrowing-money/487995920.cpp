#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'demandingMoney' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY money
 *  2. 2D_INTEGER_ARRAY roads
 */

vector<long> demandingMoney(vector<int> money, vector<vector<int>> roads) {
    int n = (int)money.size();
    vector<unsigned long long> adj(n, 0);
    for (size_t i = 0; i < roads.size(); i++) {
        int a = roads[i][0] - 1;
        int b = roads[i][1] - 1;
        adj[a] |= (1ULL << b);
        adj[b] |= (1ULL << a);
    }
    int n1 = n / 2;
    int n2 = n - n1;
    vector<unsigned int> adjL(n1, 0);
    vector<unsigned int> crossL(n1, 0);
    for (int i = 0; i < n1; i++) {
        adjL[i] = (unsigned int)(adj[i] & ((1ULL << n1) - 1));
        crossL[i] = (unsigned int)((adj[i] >> n1) & ((1ULL << n2) - 1));
    }
    vector<unsigned int> adjR(n2, 0);
    for (int j = 0; j < n2; j++) {
        adjR[j] = (unsigned int)((adj[n1 + j] >> n1) & ((1ULL << n2) - 1));
    }
    int sizeL = 1 << n1;
    vector<int> weightL(sizeL, 0);
    vector<unsigned int> blockedL(sizeL, 0);
    vector<char> indepL(sizeL, 0);
    indepL[0] = 1;
    for (int mask = 1; mask < sizeL; mask++) {
        int b = __builtin_ctz((unsigned int)mask);
        int prev = mask ^ (1 << b);
        weightL[mask] = weightL[prev] + money[b];
        blockedL[mask] = blockedL[prev] | crossL[b];
        indepL[mask] = indepL[prev] && ((adjL[b] & (unsigned int)prev) == 0);
    }
    int sizeR = 1 << n2;
    vector<int> weightR(sizeR, 0);
    vector<char> indepR(sizeR, 0);
    indepR[0] = 1;
    for (int mask = 1; mask < sizeR; mask++) {
        int b = __builtin_ctz((unsigned int)mask);
        int prev = mask ^ (1 << b);
        weightR[mask] = weightR[prev] + money[n1 + b];
        indepR[mask] = indepR[prev] && ((adjR[b] & (unsigned int)prev) == 0);
    }
    vector<int> bestW(sizeR, -1);
    vector<long long> bestC(sizeR, 0);
    for (int mask = 0; mask < sizeL; mask++) {
        if (!indepL[mask]) {
            continue;
        }
        unsigned int blocked = blockedL[mask];
        if (weightL[mask] > bestW[blocked]) {
            bestW[blocked] = weightL[mask];
            bestC[blocked] = 1;
        } else if (weightL[mask] == bestW[blocked]) {
            bestC[blocked]++;
        }
    }
    for (int bit = 0; bit < n2; bit++) {
        for (int mask = 0; mask < sizeR; mask++) {
            if (mask & (1 << bit)) {
                int sub = mask ^ (1 << bit);
                if (bestW[sub] > bestW[mask]) {
                    bestW[mask] = bestW[sub];
                    bestC[mask] = bestC[sub];
                } else if (bestW[sub] == bestW[mask] && bestW[sub] >= 0) {
                    bestC[mask] += bestC[sub];
                }
            }
        }
    }
    int fullR = sizeR - 1;
    int maxWeight = -1;
    long long ways = 0;
    for (int mask = 0; mask < sizeR; mask++) {
        if (!indepR[mask]) {
            continue;
        }
        int allowed = fullR ^ mask;
        int cand = weightR[mask] + bestW[allowed];
        if (cand > maxWeight) {
            maxWeight = cand;
            ways = bestC[allowed];
        } else if (cand == maxWeight) {
            ways += bestC[allowed];
        }
    }
    vector<long> answer;
    answer.push_back(maxWeight);
    answer.push_back((long)ways);
    return answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    string money_temp_temp;
    getline(cin, money_temp_temp);

    vector<string> money_temp = split(rtrim(money_temp_temp));

    vector<int> money(n);

    for (int i = 0; i < n; i++) {
        int money_item = stoi(money_temp[i]);

        money[i] = money_item;
    }

    vector<vector<int>> roads(m);

    for (int i = 0; i < m; i++) {
        roads[i].resize(2);

        string roads_row_temp_temp;
        getline(cin, roads_row_temp_temp);

        vector<string> roads_row_temp = split(rtrim(roads_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int roads_row_item = stoi(roads_row_temp[j]);

            roads[i][j] = roads_row_item;
        }
    }

    vector<long> result = demandingMoney(money, roads);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << " ";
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
