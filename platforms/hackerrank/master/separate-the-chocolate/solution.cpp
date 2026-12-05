#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'separateTheChocolate' function below.
 * The function is expected to return an INTEGER.
 * The function accepts STRING_ARRAY chocolate as parameter.
 */

unsigned long long separateTheChocolate(vector<string> chocolate, int K) {
    int M = (int)chocolate.size();
    if (M == 0) {
        return 0ULL;
    }
    int N = (int)chocolate[0].size();
    if (N == 0) {
        return 0ULL;
    }
    vector<string> grid = chocolate;
    int H = M;
    int W = N;
    if (W > H) {
        vector<string> transposed(W, string(H, 'U'));
        for (int i = 0; i < H; i++) {
            for (int j = 0; j < W; j++) {
                transposed[j][i] = grid[i][j];
            }
        }
        grid = transposed;
        swap(H, W);
    }
    int total = H * W;
    if (total < 1) {
        return 0ULL;
    }    vector<vector<int>> rowMasks(H);
    for (int r = 0; r < H; r++) {
        for (int mask = 0; mask < (1 << W); mask++) {
            bool ok = true;
            for (int c = 0; c < W; c++) {
                int col = (mask >> c) & 1;
                char ch = grid[r][c];
                if (ch == 'T' && col != 0) {
                    ok = false;
                }
                if (ch == 'D' && col != 1) {
                    ok = false;
                }
            }
            if (ok) {
                rowMasks[r].push_back(mask);
            }
        }
    }
    auto packKey = [&](int colorMask, const array<int, 8> &labels, int closedMask, int cnt0) -> unsigned long long {
        unsigned long long key = (unsigned long long)(colorMask & 255);
        for (int c = 0; c < 8; c++) {
            key |= ((unsigned long long)(labels[c] & 7)) << (8 + 3 * c);
        }
        key |= ((unsigned long long)(closedMask & 3)) << 32;
        key |= ((unsigned long long)(cnt0 & 127)) << 34;
        return key;
    };
    unordered_map<unsigned long long, unsigned long long> dp;
    unordered_map<unsigned long long, unsigned long long> ndp;
    dp.reserve(100000);
    ndp.reserve(100000);
    for (int mask : rowMasks[0]) {
        array<int, 8> labels;
        labels.fill(0);
        int nextId = 0;
        int cnt0 = 0;
        for (int c = 0; c < W; c++) {
            int col = (mask >> c) & 1;
            if (col == 0) {
                cnt0++;
            }
            if (c > 0 && ((mask >> (c - 1)) & 1) == col) {
                labels[c] = labels[c - 1];
            } else {
                labels[c] = nextId++;
            }
        }
        unsigned long long key = packKey(mask, labels, 0, cnt0);
        dp[key] += 1ULL;
    }
    int parentArr[16];
    function<int(int)> findRoot = [&](int x) -> int {
        int root = x;
        while (parentArr[root] != root) {
            root = parentArr[root];
        }
        while (parentArr[x] != x) {
            int nxt = parentArr[x];
            parentArr[x] = root;
            x = nxt;
        }
        return root;
    };
    for (int r = 1; r < H; r++) {
        ndp.clear();
        for (auto &entry : dp) {
            unsigned long long key = entry.first;
            unsigned long long ways = entry.second;
            int prevMask = (int)(key & 255ULL);
            array<int, 8> prevLabels;
            prevLabels.fill(0);
            for (int c = 0; c < 8; c++) {
                prevLabels[c] = (int)((key >> (8 + 3 * c)) & 7ULL);
            }
            int closedMask = (int)((key >> 32) & 3ULL);
            int cnt0Prev = (int)((key >> 34) & 127ULL);
            int prevColor[8];
            for (int c = 0; c < W; c++) {
                prevColor[c] = (prevMask >> c) & 1;
            }
            int prevCompColor[8];
            int prevCompCount = 0;
            for (int c = 0; c < W; c++) {
                prevCompCount = max(prevCompCount, prevLabels[c] + 1);
            }
            for (int i = 0; i < prevCompCount; i++) {
                prevCompColor[i] = -1;
            }
            for (int c = 0; c < W; c++) {
                prevCompColor[prevLabels[c]] = prevColor[c];
            }
            for (int mask : rowMasks[r]) {
                int currColor[8];
                int cnt0Curr = 0;
                bool bad = false;
                for (int c = 0; c < W; c++) {
                    currColor[c] = (mask >> c) & 1;
                    if (currColor[c] == 0) {
                        cnt0Curr++;
                    }
                    if (closedMask & (1 << currColor[c])) {
                        bad = true;
                    }
                }
                if (bad) {
                    continue;
                }
                for (int c = 0; c + 1 < W; c++) {
                    if (prevColor[c] == prevColor[c + 1] && currColor[c] == currColor[c + 1] && prevColor[c] == currColor[c]) {
                        bad = true;
                        break;
                    }
                }
                if (bad) {
                    continue;
                }
                int totalNodes = W + prevCompCount;
                for (int i = 0; i < totalNodes; i++) {
                    parentArr[i] = i;
                }
                auto unite = [&](int a, int b) {
                    int ra = findRoot(a);
                    int rb = findRoot(b);
                    if (ra != rb) {
                        parentArr[ra] = rb;
                    }
                };
                for (int c = 1; c < W; c++) {
                    if (currColor[c] == currColor[c - 1]) {
                        unite(c, c - 1);
                    }
                }
                for (int c = 0; c < W; c++) {
                    if (currColor[c] == prevColor[c]) {
                        unite(c, W + prevLabels[c]);
                    }
                }
                int newClosed = closedMask;
                for (int pc = 0; pc < prevCompCount; pc++) {
                    int rootPc = findRoot(W + pc);
                    bool present = false;
                    for (int c = 0; c < W; c++) {
                        if (findRoot(c) == rootPc) {
                            present = true;
                            break;
                        }
                    }
                    if (!present) {
                        int col = prevCompColor[pc];
                        int cntCompColor = 0;
                        for (int q = 0; q < prevCompCount; q++) {
                            if (prevCompColor[q] == col) {
                                cntCompColor++;
                            }
                        }
                        if (cntCompColor != 1) {
                            bad = true;
                            break;
                        }
                        bool hasCurrColor = false;
                        for (int c = 0; c < W; c++) {
                            if (currColor[c] == col) {
                                hasCurrColor = true;
                                break;
                            }
                        }
                        if (hasCurrColor) {
                            bad = true;
                            break;
                        }
                        newClosed |= (1 << col);
                    }
                }
                if (bad) {
                    continue;
                }
                array<int, 8> newLabels;
                newLabels.fill(0);
                int rootToId[16];
                for (int i = 0; i < totalNodes; i++) {
                    rootToId[i] = -1;
                }
                int nextId = 0;
                for (int c = 0; c < W; c++) {
                    int root = findRoot(c);
                    if (rootToId[root] == -1) {
                        rootToId[root] = nextId++;
                    }
                    newLabels[c] = rootToId[root];
                }
                unsigned long long nkey = packKey(mask, newLabels, newClosed, cnt0Prev + cnt0Curr);
                auto it = ndp.find(nkey);
                if (it == ndp.end()) {
                    ndp[nkey] = ways;
                } else {
                    it->second += ways;
                }
            }
        }
        dp.swap(ndp);
        if (dp.empty()) {
            break;
        }
    }
    unsigned long long answer = 0ULL;
    for (auto &entry : dp) {
        unsigned long long key = entry.first;
        int colorMask = (int)(key & 255ULL);
        array<int, 8> labels;
        labels.fill(0);
        for (int c = 0; c < 8; c++) {
            labels[c] = (int)((key >> (8 + 3 * c)) & 7ULL);
        }
        int closedMask = (int)((key >> 32) & 3ULL);
        int cnt0 = (int)((key >> 34) & 127ULL);
        if (abs(cnt0 - (total - cnt0)) > K) {
            continue;
        }
        bool ok = true;
        for (int col = 0; col < 2; col++) {
            bool seen[8] = {false, false, false, false, false, false, false, false};
            int compCnt = 0;
            for (int c = 0; c < W; c++) {
                if (((colorMask >> c) & 1) == col && !seen[labels[c]]) {
                    seen[labels[c]] = true;
                    compCnt++;
                }
            }
            int colCnt = (col == 0 ? cnt0 : total - cnt0);
            if (colCnt == 0) {
                continue;
            }
            if (closedMask & (1 << col)) {
                if (compCnt != 0) {
                    ok = false;
                }
            } else {
                if (compCnt != 1) {
                    ok = false;
                }
            }
        }        if (ok) {
            answer += entry.second;
        }
    }
    return answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int m = stoi(first_multiple_input[0]);

    int n = stoi(first_multiple_input[1]);

    int k = stoi(first_multiple_input[2]);

    vector<string> chocolate(m);

    for (int i = 0; i < m; i++) {
        string chocolate_item;
        getline(cin, chocolate_item);

        chocolate[i] = chocolate_item;
    }

    unsigned long long result = separateTheChocolate(chocolate, k);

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
