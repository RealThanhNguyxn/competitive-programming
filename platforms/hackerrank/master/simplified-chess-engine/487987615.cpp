#include <bits/stdc++.h>

using namespace std;

vector<string> split_string(string);

// Complete the simplifiedChessEngine function below.
string simplifiedChessEngine(vector<vector<char>> whites, vector<vector<char>> blacks, int moves) {
    vector<string> board(4, string(4, '.'));
    for (int i = 0; i < (int)whites.size(); i++) {
        int x = whites[i][1] - 'A';
        int y = whites[i][2] - '1';
        board[y][x] = whites[i][0];
    }
    for (int i = 0; i < (int)blacks.size(); i++) {
        int x = blacks[i][1] - 'A';
        int y = blacks[i][2] - '1';
        board[y][x] = tolower(blacks[i][0]);
    }
    unordered_map<string, char> memo;
    function<bool(int, bool)> dfs = [&](int left, bool whiteTurn) -> bool {
        if (left == 0) {
            return false;
        }
        string key;
        for (int y = 0; y < 4; y++) {
            key += board[y];
        }
        key.push_back(char('0' + left));
        key.push_back(whiteTurn ? 'W' : 'B');
        unordered_map<string, char>::iterator it = memo.find(key);
        if (it != memo.end()) {
            return it->second != 0;
        }
        vector<int> fromX;
        vector<int> fromY;
        vector<int> toX;
        vector<int> toY;
        const int knightDx[8] = {1, 2, 2, 1, -1, -2, -2, -1};
        const int knightDy[8] = {2, 1, -1, -2, -2, -1, 1, 2};
        const int orthoDx[4] = {1, -1, 0, 0};
        const int orthoDy[4] = {0, 0, 1, -1};
        const int diagDx[4] = {1, 1, -1, -1};
        const int diagDy[4] = {1, -1, 1, -1};
        for (int y = 0; y < 4; y++) {
            for (int x = 0; x < 4; x++) {
                char pc = board[y][x];
                if (pc == '.') {
                    continue;
                }
                bool isWhite = pc >= 'A' && pc <= 'Z';
                if (isWhite != whiteTurn) {
                    continue;
                }
                char type = toupper(pc);
                if (type == 'N') {
                    for (int d = 0; d < 8; d++) {
                        int nx = x + knightDx[d];
                        int ny = y + knightDy[d];
                        if (nx < 0 || nx >= 4 || ny < 0 || ny >= 4) {
                            continue;
                        }
                        char target = board[ny][nx];
                        if (target != '.') {
                            bool targetWhite = target >= 'A' && target <= 'Z';
                            if (targetWhite == whiteTurn) {
                                continue;
                            }
                        }
                        fromX.push_back(x);
                        fromY.push_back(y);
                        toX.push_back(nx);
                        toY.push_back(ny);
                    }
                } else {
                    for (int d = 0; d < 8; d++) {
                        if (d < 4 && type == 'B') {
                            continue;
                        }
                        if (d >= 4 && type == 'R') {
                            continue;
                        }
                        int dx = d < 4 ? orthoDx[d] : diagDx[d - 4];
                        int dy = d < 4 ? orthoDy[d] : diagDy[d - 4];
                        int nx = x + dx;
                        int ny = y + dy;
                        while (nx >= 0 && nx < 4 && ny >= 0 && ny < 4) {
                            char target = board[ny][nx];
                            if (target == '.') {
                                fromX.push_back(x);
                                fromY.push_back(y);
                                toX.push_back(nx);
                                toY.push_back(ny);
                            } else {
                                bool targetWhite = target >= 'A' && target <= 'Z';
                                if (targetWhite != whiteTurn) {
                                    fromX.push_back(x);
                                    fromY.push_back(y);
                                    toX.push_back(nx);
                                    toY.push_back(ny);
                                }
                                break;
                            }
                            nx += dx;
                            ny += dy;
                        }
                    }
                }
            }
        }
        bool result;
        if (whiteTurn) {
            result = false;
            for (int i = 0; i < (int)fromX.size(); i++) {
                if (board[toY[i]][toX[i]] == 'q') {
                    result = true;
                    break;
                }
            }
            if (!result) {
                for (int i = 0; i < (int)fromX.size(); i++) {
                    char captured = board[toY[i]][toX[i]];
                    board[toY[i]][toX[i]] = board[fromY[i]][fromX[i]];
                    board[fromY[i]][fromX[i]] = '.';
                    if (dfs(left - 1, false)) {
                        result = true;
                    }
                    board[fromY[i]][fromX[i]] = board[toY[i]][toX[i]];
                    board[toY[i]][toX[i]] = captured;
                    if (result) {
                        break;
                    }
                }
            }
        } else {
            if (fromX.empty()) {
                result = dfs(left - 1, true);
            } else {
                result = true;
                for (int i = 0; i < (int)fromX.size(); i++) {
                    if (board[toY[i]][toX[i]] == 'Q') {
                        result = false;
                        break;
                    }
                }
                if (result) {
                    for (int i = 0; i < (int)fromX.size(); i++) {
                        char captured = board[toY[i]][toX[i]];
                        board[toY[i]][toX[i]] = board[fromY[i]][fromX[i]];
                        board[fromY[i]][fromX[i]] = '.';
                        if (!dfs(left - 1, true)) {
                            result = false;
                        }
                        board[fromY[i]][fromX[i]] = board[toY[i]][toX[i]];
                        board[toY[i]][toX[i]] = captured;
                        if (!result) {
                            break;
                        }
                    }
                }
            }
        }
        memo[key] = result ? 1 : 0;
        return result;
    };
    return dfs(moves, true) ? "YES" : "NO";
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    int g;
    cin >> g;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int g_itr = 0; g_itr < g; g_itr++) {
        string wbm_temp;
        getline(cin, wbm_temp);

        vector<string> wbm = split_string(wbm_temp);

        int w = stoi(wbm[0]);

        int b = stoi(wbm[1]);

        int m = stoi(wbm[2]);

        vector<vector<char>> whites(w);
        for (int whites_row_itr = 0; whites_row_itr < w; whites_row_itr++) {
            whites[whites_row_itr].resize(3);

            for (int whites_column_itr = 0; whites_column_itr < 3; whites_column_itr++) {
                cin >> whites[whites_row_itr][whites_column_itr];

                if (whites_column_itr != 3 - 1) {
                    cin.ignore(numeric_limits<streamsize>::max(), ' ');
                }
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        vector<vector<char>> blacks(b);
        for (int blacks_row_itr = 0; blacks_row_itr < b; blacks_row_itr++) {
            blacks[blacks_row_itr].resize(3);

            for (int blacks_column_itr = 0; blacks_column_itr < 3; blacks_column_itr++) {
                cin >> blacks[blacks_row_itr][blacks_column_itr];

                if (blacks_column_itr != 3 - 1) {
                    cin.ignore(numeric_limits<streamsize>::max(), ' ');
                }
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        string result = simplifiedChessEngine(whites, blacks, m);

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
