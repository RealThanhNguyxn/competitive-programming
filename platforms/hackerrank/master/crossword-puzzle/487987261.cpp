#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'crosswordPuzzle' function below.
 *
 * The function is expected to return a STRING_ARRAY.
 * The function accepts following parameters:
 *  1. STRING_ARRAY crossword
 *  2. STRING words
 */

vector<string> crosswordPuzzle(vector<string> crossword, string words) {
    vector<string> ws;
    string cur;
    for (int i = 0; i <= (int)words.size(); i++) {
        if (i == (int)words.size() || words[i] == ';') {
            if (!cur.empty()) {
                ws.push_back(cur);
            }
            cur.clear();
        } else {
            cur.push_back(words[i]);
        }
    }
    struct Slot {
        int r;
        int c;
        int len;
        int dir;
    };
    vector<Slot> slots;
    for (int r = 0; r < 10; r++) {
        int c = 0;
        while (c < 10) {
            if (crossword[r][c] == '-') {
                int start = c;
                while (c < 10 && crossword[r][c] == '-') {
                    c++;
                }
                if (c - start >= 2) {
                    slots.push_back({r, start, c - start, 0});
                }
            } else {
                c++;
            }
        }
    }
    for (int c = 0; c < 10; c++) {
        int r = 0;
        while (r < 10) {
            if (crossword[r][c] == '-') {
                int start = r;
                while (r < 10 && crossword[r][c] == '-') {
                    r++;
                }
                if (r - start >= 2) {
                    slots.push_back({start, c, r - start, 1});
                }
            } else {
                r++;
            }
        }
    }
    vector<int> used(ws.size(), 0);
    function<bool(int)> solve = [&](int idx) -> bool {
        if (idx == (int)slots.size()) {
            return true;
        }
        Slot s = slots[idx];
        for (int w = 0; w < (int)ws.size(); w++) {
            if (used[w] || (int)ws[w].size() != s.len) {
                continue;
            }
            bool ok = true;
            for (int t = 0; t < s.len; t++) {
                int rr = (s.dir == 0) ? s.r : s.r + t;
                int cc = (s.dir == 0) ? s.c + t : s.c;
                if (crossword[rr][cc] != '-' && crossword[rr][cc] != ws[w][t]) {
                    ok = false;
                    break;
                }
            }
            if (!ok) {
                continue;
            }
            vector<pair<int, int>> placed;
            for (int t = 0; t < s.len; t++) {
                int rr = (s.dir == 0) ? s.r : s.r + t;
                int cc = (s.dir == 0) ? s.c + t : s.c;
                if (crossword[rr][cc] == '-') {
                    crossword[rr][cc] = ws[w][t];
                    placed.push_back({rr, cc});
                }
            }
            used[w] = 1;
            if (solve(idx + 1)) {
                return true;
            }
            used[w] = 0;
            for (int t = 0; t < (int)placed.size(); t++) {
                crossword[placed[t].first][placed[t].second] = '-';
            }
        }
        return false;
    };
    solve(0);
    return crossword;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    vector<string> crossword(10);

    for (int i = 0; i < 10; i++) {
        string crossword_item;
        getline(cin, crossword_item);

        crossword[i] = crossword_item;
    }

    string words;
    getline(cin, words);

    vector<string> result = crosswordPuzzle(crossword, words);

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
