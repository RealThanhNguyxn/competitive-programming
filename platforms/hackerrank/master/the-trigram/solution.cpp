#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string text((istreambuf_iterator<char>(cin)), istreambuf_iterator<char>());

    vector<vector<string>> sentences;
    vector<string> cur;
    string word;
    auto flushWord = [&]() {
        if (!word.empty()) {
            cur.push_back(word);
            word.clear();
        }
    };
    for (char ch : text) {
        if (isalpha((unsigned char)ch)) {
            word += (char)tolower((unsigned char)ch);
        } else if (ch == '.') {
            flushWord();
            if (!cur.empty()) {
                sentences.push_back(cur);
                cur.clear();
            }
        } else {
            flushWord();
        }
    }
    flushWord();
    if (!cur.empty()) sentences.push_back(cur);

    unordered_map<string, int> count;
    unordered_map<string, int> firstPos;
    int pos = 0;
    string best;
    int bestCount = 0, bestPos = 0;
    for (auto& s : sentences) {
        for (size_t i = 0; i + 2 < s.size(); i++) {
            string tri = s[i] + " " + s[i + 1] + " " + s[i + 2];
            if (!count.count(tri)) firstPos[tri] = pos;
            int c = ++count[tri];
            pos++;
            if (c > bestCount || (c == bestCount && firstPos[tri] < bestPos)) {
                best = tri;
                bestCount = c;
                bestPos = firstPos[tri];
            }
        }
    }
    cout << best << "\n";
    return 0;
}
