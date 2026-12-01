#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'hanoi' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY posts as parameter.
 */

int hanoi(vector<int> posts) {
    int n = posts.size();
    int pow4[10];
    pow4[0] = 1;
    for (int i = 1; i <= n; i++) {
        pow4[i] = pow4[i - 1] * 4;
    }
    int start = 0;
    for (int i = 0; i < n; i++) {
        start += (posts[i] - 1) * pow4[i];
    }
    vector<int> dist(pow4[n], -1);
    queue<int> q;
    dist[start] = 0;
    q.push(start);
    int rods[10];
    int topDisk[4];
    while (!q.empty()) {
        int state = q.front();
        q.pop();
        if (state == 0) {
            return dist[state];
        }
        int temp = state;
        for (int i = 0; i < n; i++) {
            rods[i] = temp % 4;
            temp /= 4;
        }
        for (int r = 0; r < 4; r++) {
            topDisk[r] = n + 1;
        }
        for (int i = 0; i < n; i++) {
            if (i + 1 < topDisk[rods[i]]) {
                topDisk[rods[i]] = i + 1;
            }
        }
        for (int from = 0; from < 4; from++) {
            int disk = topDisk[from];
            if (disk == n + 1) {
                continue;
            }
            for (int to = 0; to < 4; to++) {
                if (to == from) {
                    continue;
                }
                if (disk < topDisk[to]) {
                    int nextState = state + (to - from) * pow4[disk - 1];
                    if (dist[nextState] == -1) {
                        dist[nextState] = dist[state] + 1;
                        q.push(nextState);
                    }
                }
            }
        }
    }
    return -1;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string loc_temp_temp;
    getline(cin, loc_temp_temp);

    vector<string> loc_temp = split(rtrim(loc_temp_temp));

    vector<int> loc(n);

    for (int i = 0; i < n; i++) {
        int loc_item = stoi(loc_temp[i]);

        loc[i] = loc_item;
    }

    int res = hanoi(loc);

    fout << res << "\n";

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
