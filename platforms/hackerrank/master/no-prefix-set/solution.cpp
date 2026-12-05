#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'noPrefix' function below.
 *
 * The function accepts STRING_ARRAY words as parameter.
 */

void noPrefix(vector<string> words) {
    vector<array<int, 10>> nxt;
    vector<int> isEnd;
    array<int, 10> root;
    root.fill(-1);
    nxt.push_back(root);
    isEnd.push_back(0);
    for (int wi = 0; wi < (int)words.size(); wi++) {
        string w = words[wi];
        int node = 0;
        bool bad = false;
        for (int i = 0; i < (int)w.size(); i++) {
            if (isEnd[node]) {
                bad = true;
                break;
            }
            int c = w[i] - 'a';
            if (nxt[node][c] == -1) {
                array<int, 10> nd;
                nd.fill(-1);
                nxt[node][c] = nxt.size();
                nxt.push_back(nd);
                isEnd.push_back(0);
            }
            node = nxt[node][c];
        }
        if (!bad && isEnd[node]) {
            bad = true;
        }
        if (!bad) {
            for (int c = 0; c < 10; c++) {
                if (nxt[node][c] != -1) {
                    bad = true;
                }
            }
        }
        if (bad) {
            cout << "BAD SET\n";
            cout << w << "\n";
            return;
        }
        isEnd[node] = 1;
    }
    cout << "GOOD SET\n";
}

int main()
{
    string n_temp;    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    vector<string> words(n);

    for (int i = 0; i < n; i++) {
        string words_item;
        getline(cin, words_item);

        words[i] = words_item;
    }

    noPrefix(words);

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
