#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'hyperStrings' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER m
 *  2. STRING_ARRAY H
 */

int hyperStrings(int m, vector<string> H) {
    const int MOD = 1000000007;
    vector<string> words;
    for (size_t i = 0; i < H.size(); i++) {
        string cur;
        for (size_t j = 0; j < H[i].size(); j++) {
            char ch = H[i][j];
            bool isLetter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
            if (isLetter) {
                cur.push_back(ch);
            } else if (!cur.empty()) {
                words.push_back(cur);
                cur.clear();
            }
        }
        if (!cur.empty()) {
            words.push_back(cur);
        }
    }
    H = words;
    vector<array<int, 26>> child;
    vector<char> terminal;
    array<int, 26> rootChild;
    rootChild.fill(-1);
    child.push_back(rootChild);
    terminal.push_back(0);
    vector<int> letters;
    vector<int> seenLetter(26, 0);
    for (size_t i = 0; i < H.size(); i++) {
        int v = 0;
        for (size_t j = 0; j < H[i].size(); j++) {
            char ch = H[i][j];
            int c = -1;
            if (ch >= 'a' && ch <= 'z') {
                c = ch - 'a';
            } else if (ch >= 'A' && ch <= 'Z') {
                c = ch - 'A';
            }
            if (c < 0) {
                continue;
            }
            if (!seenLetter[c]) {
                seenLetter[c] = 1;
                letters.push_back(c);
            }
            if (child[v][c] == -1) {
                child[v][c] = (int)child.size();
                array<int, 26> nc;
                nc.fill(-1);
                child.push_back(nc);
                terminal.push_back(0);
            }
            v = child[v][c];
        }
        terminal[v] = 1;
    }
    int nodeCnt = (int)child.size();
    vector<vector<int>> states;
    vector<vector<int>> trans;
    vector<char> hasRoot;
    map<vector<int>, int> stateId;
    vector<int> start;
    start.push_back(0);
    states.push_back(start);
    stateId[start] = 0;
    hasRoot.push_back(1);
    trans.push_back(vector<int>(letters.size(), -1));
    queue<int> q;
    q.push(0);
    vector<char> inNext(nodeCnt, 0);
    while (!q.empty()) {
        int sid = q.front();
        q.pop();
        for (size_t li = 0; li < letters.size(); li++) {
            int c = letters[li];
            vector<int> nextSet;
            bool rootIn = false;
            for (size_t k = 0; k < states[sid].size(); k++) {
                int v = states[sid][k];
                int w = child[v][c];
                if (w != -1 && !inNext[w]) {
                    inNext[w] = 1;
                    nextSet.push_back(w);
                    if (terminal[w] && !inNext[0]) {
                        inNext[0] = 1;
                        nextSet.push_back(0);
                        rootIn = true;
                    }
                }
            }
            for (size_t k = 0; k < nextSet.size(); k++) {
                inNext[nextSet[k]] = 0;
            }
            if (nextSet.empty()) {
                trans[sid][li] = -1;
                continue;
            }
            sort(nextSet.begin(), nextSet.end());
            auto it = stateId.find(nextSet);
            int nid;
            if (it == stateId.end()) {
                nid = (int)states.size();
                stateId[nextSet] = nid;
                states.push_back(nextSet);
                hasRoot.push_back(rootIn ? 1 : 0);
                trans.push_back(vector<int>(letters.size(), -1));
                q.push(nid);
            } else {
                nid = it->second;
            }
            trans[sid][li] = nid;
        }
    }
    int S = (int)states.size();
    vector<int> dp(S, 0);
    vector<int> ndp(S, 0);
    dp[0] = 1;
    long long ans = 0;
    for (int len = 0; len <= m; len++) {
        for (int sId = 0; sId < S; sId++) {
            if (dp[sId] && hasRoot[sId]) {
                ans += dp[sId];
                if (ans >= (1LL << 60)) {
                    ans %= MOD;
                }
            }
        }
        if (len == m) {
            break;
        }
        fill(ndp.begin(), ndp.end(), 0);
        for (int sId = 0; sId < S; sId++) {
            if (!dp[sId]) {
                continue;
            }
            for (size_t li = 0; li < letters.size(); li++) {
                int nid = trans[sId][li];
                if (nid != -1) {
                    ndp[nid] += dp[sId];
                    if (ndp[nid] >= MOD) {
                        ndp[nid] -= MOD;
                    }
                }
            }
        }
        dp.swap(ndp);
    }
    return (int)(ans % MOD);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int m = stoi(first_multiple_input[1]);

    vector<string> H(n);

    for (int i = 0; i < n; i++) {
        string H_item;
        getline(cin, H_item);

        H[i] = H_item;
    }

    int result = hyperStrings(m, H);

    fout << result << "\n";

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
