#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);



int main()
{
    string g_temp;
    getline(cin, g_temp);

    int g = stoi(ltrim(rtrim(g_temp)));

    for (int g_itr = 0; g_itr < g; g_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int w = stoi(first_multiple_input[0]);

        int b = stoi(first_multiple_input[1]);

        int m = stoi(first_multiple_input[2]);

        vector<vector<string>> white(w);

        for (int i = 0; i < w; i++) {
            white[i].resize(3);

            string white_row_temp_temp;
            getline(cin, white_row_temp_temp);

            vector<string> white_row_temp = split(rtrim(white_row_temp_temp));

            for (int j = 0; j < 3; j++) {
                string white_row_item = white_row_temp[j];

                white[i][j] = white_row_item;
            }
        }

        vector<vector<string>> black(b);

        for (int i = 0; i < b; i++) {
            black[i].resize(3);

            string black_row_temp_temp;
            getline(cin, black_row_temp_temp);

            vector<string> black_row_temp = split(rtrim(black_row_temp_temp));

            for (int j = 0; j < 3; j++) {
                string black_row_item = black_row_temp[j];

                black[i][j] = black_row_item;
            }
        }

        using Board = array<array<int, 4>, 4>;
        Board board = {};
        auto pieceCode = [](char tp) {
            if (tp == 'Q') {
                return 1;
            }
            if (tp == 'R') {
                return 2;
            }
            if (tp == 'B') {
                return 3;
            }
            if (tp == 'N') {
                return 4;
            }
            return 5;
        };
        for (int i = 0; i < w; i++) {
            int cc = white[i][1][0] - 'A';
            int rr = white[i][2][0] - '1';
            board[rr][cc] = pieceCode(white[i][0][0]);
        }
        for (int i = 0; i < b; i++) {
            int cc = black[i][1][0] - 'A';
            int rr = black[i][2][0] - '1';
            board[rr][cc] = -pieceCode(black[i][0][0]);
        }
        struct Move {
            int fr;
            int fc;
            int tr;
            int tc;
            int promo;
        };
        auto genMoves = [&](const Board& bd, bool whiteTurn) {
            vector<Move> moves;
            const int rookDirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
            const int bishopDirs[4][2] = {{1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
            const int knightDirs[8][2] = {{1, 2}, {2, 1}, {-1, 2}, {-2, 1}, {1, -2}, {2, -1}, {-1, -2}, {-2, -1}};
            for (int r = 0; r < 4; r++) {
                for (int c = 0; c < 4; c++) {
                    int v = bd[r][c];
                    if (v == 0 || (v > 0) != whiteTurn) {
                        continue;
                    }
                    int type = abs(v);
                    if (type == 5) {
                        int dir = whiteTurn ? 1 : -1;
                        int nr = r + dir;
                        int promoRow = whiteTurn ? 3 : 0;
                        if (nr >= 0 && nr < 4 && bd[nr][c] == 0) {
                            if (nr == promoRow) {
                                moves.push_back({r, c, nr, c, 2});
                                moves.push_back({r, c, nr, c, 3});
                                moves.push_back({r, c, nr, c, 4});
                            } else {
                                moves.push_back({r, c, nr, c, 0});
                            }
                        }
                        for (int dc = -1; dc <= 1; dc += 2) {
                            int nc = c + dc;
                            if (nr < 0 || nr >= 4 || nc < 0 || nc >= 4) {
                                continue;
                            }
                            int target = bd[nr][nc];
                            if (target != 0 && (target > 0) != whiteTurn) {
                                if (nr == promoRow) {
                                    moves.push_back({r, c, nr, nc, 2});
                                    moves.push_back({r, c, nr, nc, 3});
                                    moves.push_back({r, c, nr, nc, 4});
                                } else {
                                    moves.push_back({r, c, nr, nc, 0});
                                }
                            }
                        }
                    } else if (type == 4) {
                        for (int d = 0; d < 8; d++) {
                            int nr = r + knightDirs[d][0];
                            int nc = c + knightDirs[d][1];
                            if (nr < 0 || nr >= 4 || nc < 0 || nc >= 4) {
                                continue;
                            }
                            int target = bd[nr][nc];
                            if (target == 0 || (target > 0) != whiteTurn) {
                                moves.push_back({r, c, nr, nc, 0});
                            }
                        }
                    } else {
                        for (int d = 0; d < 8; d++) {
                            int dr = 0;
                            int dc = 0;
                            if (d < 4) {
                                if (type == 3) {
                                    continue;
                                }
                                dr = rookDirs[d][0];
                                dc = rookDirs[d][1];
                            } else {
                                if (type == 2) {
                                    continue;
                                }
                                dr = bishopDirs[d - 4][0];
                                dc = bishopDirs[d - 4][1];
                            }
                            int nr = r + dr;
                            int nc = c + dc;
                            while (nr >= 0 && nr < 4 && nc >= 0 && nc < 4) {
                                int target = bd[nr][nc];
                                if (target == 0) {
                                    moves.push_back({r, c, nr, nc, 0});
                                } else if ((target > 0) != whiteTurn) {
                                    moves.push_back({r, c, nr, nc, 0});
                                    break;
                                } else {
                                    break;
                                }
                                nr += dr;
                                nc += dc;
                            }
                        }
                    }
                }
            }
            return moves;
        };
        unordered_map<string, char> memo;
        function<bool(Board, bool, int)> whiteWins = [&](Board bd, bool whiteTurn, int depthLeft) -> bool {
            if (depthLeft == 0) {
                return false;
            }
            string key;
            key.reserve(18);
            for (int r = 0; r < 4; r++) {
                for (int c = 0; c < 4; c++) {
                    key.push_back((char)(bd[r][c] + 5));
                }
            }
            key.push_back(whiteTurn ? 'W' : 'B');
            key.push_back((char)depthLeft);
            auto it = memo.find(key);
            if (it != memo.end()) {
                return it->second;
            }
            vector<Move> moves = genMoves(bd, whiteTurn);
            bool result;
            if (moves.empty()) {
                result = !whiteTurn;
                memo[key] = (char)result;
                return result;
            }
            sort(moves.begin(), moves.end(), [&](const Move& x, const Move& y) {
                int cx = bd[x.tr][x.tc] != 0 ? 1 : 0;
                int cy = bd[y.tr][y.tc] != 0 ? 1 : 0;
                return cx > cy;
            });
            if (whiteTurn) {
                result = false;
                for (auto& mv : moves) {
                    int captured = bd[mv.tr][mv.tc];
                    if (captured == -1) {
                        result = true;
                        break;
                    }
                    Board nb = bd;
                    int piece = nb[mv.fr][mv.fc];
                    nb[mv.fr][mv.fc] = 0;
                    if (mv.promo != 0) {
                        piece = mv.promo;
                    }
                    nb[mv.tr][mv.tc] = piece;
                    if (whiteWins(nb, false, depthLeft - 1)) {
                        result = true;
                        break;
                    }
                }
            } else {
                result = true;
                for (auto& mv : moves) {
                    int captured = bd[mv.tr][mv.tc];
                    if (captured == 1) {
                        result = false;
                        break;
                    }
                    Board nb = bd;
                    int piece = nb[mv.fr][mv.fc];
                    nb[mv.fr][mv.fc] = 0;
                    if (mv.promo != 0) {
                        piece = -mv.promo;
                    }
                    nb[mv.tr][mv.tc] = piece;
                    if (!whiteWins(nb, true, depthLeft - 1)) {
                        result = false;
                        break;
                    }
                }
            }
            memo[key] = (char)result;
            return result;
        };
        bool win = whiteWins(board, true, m);
        cout << (win ? "YES" : "NO") << "\n";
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
