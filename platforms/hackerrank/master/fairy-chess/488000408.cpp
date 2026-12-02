#include <bits/stdc++.h>

using namespace std;

vector<string> split_string(string);

/*
 * Complete the fairyChess function below.
 */
int fairyChess(int m, int s, vector<string> board) {
    const int MOD = 1000000007;
    int n = (int)board.size();
    int sx = -1;
    int sy = -1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i][j] == 'L') {
                sx = i;
                sy = j;
            }
        }
    }
    int N2 = 2 * n - 1;
    vector<vector<int>> dp(n, vector<int>(n, 0));
    vector<vector<int>> ndp(n, vector<int>(n, 0));
    vector<vector<int>> rot(N2, vector<int>(N2, 0));
    vector<vector<int>> pref(N2 + 1, vector<int>(N2 + 1, 0));
    dp[sx][sy] = 1;
    for (int step = 0; step < m; step++) {
        for (int i = 0; i < N2; i++) {
            fill(rot[i].begin(), rot[i].end(), 0);
        }
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int u = i + j;
                int v = i - j + (n - 1);
                rot[u][v] = dp[i][j];
            }
        }
        for (int i = 0; i < N2; i++) {
            for (int j = 0; j < N2; j++) {
                long long val = (long long)rot[i][j] + pref[i][j + 1] + pref[i + 1][j] - pref[i][j];
                val %= MOD;
                if (val < 0) {
                    val += MOD;
                }
                pref[i + 1][j + 1] = (int)val;
            }
        }
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (board[i][j] == 'P') {
                    ndp[i][j] = 0;
                    continue;
                }
                int u = i + j;
                int v = i - j + (n - 1);
                int u1 = max(0, u - s);
                int u2 = min(N2 - 1, u + s);
                int v1 = max(0, v - s);
                int v2 = min(N2 - 1, v + s);
                long long sum = (long long)pref[u2 + 1][v2 + 1] - pref[u1][v2 + 1] - pref[u2 + 1][v1] + pref[u1][v1];
                sum %= MOD;
                if (sum < 0) {
                    sum += MOD;
                }
                ndp[i][j] = (int)sum;
            }
        }
        dp.swap(ndp);
    }
    long long ans = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            ans += dp[i][j];
        }
    }
    return (int)(ans % MOD);


}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    int q;
    cin >> q;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string nms_temp;
        getline(cin, nms_temp);

        vector<string> nms = split_string(nms_temp);

        int n = stoi(nms[0]);

        int m = stoi(nms[1]);

        int s = stoi(nms[2]);

        vector<string> board(n);

        for (int board_itr = 0; board_itr < n; board_itr++) {
            string board_item;
            getline(cin, board_item);

            board[board_itr] = board_item;
        }

        int result = fairyChess(m, s, board);

        fout << result << "\n";
    }

    fout.close();

    return 0;
}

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
