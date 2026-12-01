#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'queensBoard' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts STRING_ARRAY board as parameter.
 */

int queensBoard(vector<string> board) {
    const long long MOD = 1000000007LL;
    int N = (int)board.size();
    int M = (int)board[0].size();
    vector<int> blocked(N, 0);
    for (int i = 0; i < N; i++) {
        int m = 0;
        for (int j = 0; j < M; j++) {
            if (board[i][j] == '#') {
                m |= (1 << j);
            }
        }
        blocked[i] = m;
    }
    static unordered_map<int, vector<pair<int, int>>> cache;
    unordered_map<int, long long> cur;
    unordered_map<int, long long> nxt;
    cur[0] = 1;
    for (int i = 0; i < N; i++) {
        nxt.clear();
        int blk = blocked[i];
        for (auto &kv : cur) {
            int state = kv.first;
            long long ways = kv.second;
            int key = (M << 20) | (blk << 15) | state;
            auto it = cache.find(key);
            if (it == cache.end()) {
                vector<pair<int, int>> trans;
                int v = state & 31;
                int dl = (state >> 5) & 31;
                int dr = (state >> 10) & 31;
                int attacked = v | dl | dr;
                int allowed = 0;
                for (int j = 0; j < M; j++) {
                    if (!((blk >> j) & 1) && !((attacked >> j) & 1)) {
                        allowed |= (1 << j);
                    }
                }
                int seg[5];
                int s = 0;
                for (int j = 0; j < M; j++) {
                    if ((blk >> j) & 1) {
                        s++;
                        seg[j] = -1;
                    } else {
                        seg[j] = s;
                    }
                }
                for (int sub = allowed; ; sub = (sub - 1) & allowed) {
                    bool ok = true;
                    for (int j1 = 0; j1 < M && ok; j1++) {
                        if (!((sub >> j1) & 1)) {
                            continue;
                        }
                        for (int j2 = j1 + 1; j2 < M; j2++) {
                            if (((sub >> j2) & 1) && seg[j1] == seg[j2]) {
                                ok = false;
                                break;
                            }
                        }
                    }
                    if (ok) {
                        int newV = 0;
                        int newDL = 0;
                        int newDR = 0;
                        for (int j = 0; j < M; j++) {
                            if (((sub >> j) & 1) || (((v >> j) & 1) && !((blk >> j) & 1))) {
                                newV |= (1 << j);
                            }
                        }
                        for (int j = 1; j < M; j++) {
                            if (((sub >> (j - 1)) & 1) || (((dr >> (j - 1)) & 1) && !((blk >> (j - 1)) & 1))) {
                                newDR |= (1 << j);
                            }
                        }
                        for (int j = 0; j + 1 < M; j++) {
                            if (((sub >> (j + 1)) & 1) || (((dl >> (j + 1)) & 1) && !((blk >> (j + 1)) & 1))) {
                                newDL |= (1 << j);
                            }
                        }
                        int ns = newV | (newDL << 5) | (newDR << 10);
                        trans.push_back(make_pair(ns, 1));
                    }
                    if (sub == 0) {
                        break;
                    }
                }
                it = cache.insert(make_pair(key, trans)).first;
            }
            for (auto &pr : it->second) {
                long long &ref = nxt[pr.first];
                ref = (ref + ways * pr.second) % MOD;
            }
        }
        cur = nxt;
    }
    long long total = 0;
    for (auto &kv : cur) {
        total = (total + kv.second) % MOD;
    }
    long long ans = (total - 1 + MOD) % MOD;
    return (int)ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int n = stoi(first_multiple_input[0]);

        int m = stoi(first_multiple_input[1]);

        vector<string> board(n);

        for (int i = 0; i < n; i++) {
            string board_item;
            getline(cin, board_item);

            board[i] = board_item;
        }

        int result = queensBoard(board);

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
