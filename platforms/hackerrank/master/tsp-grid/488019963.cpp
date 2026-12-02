#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'tspGrid' function below.
 *
   * The function is expected to return an INTEGER.
   * The function accepts following parameters:
   *  1. 2D_INTEGER_ARRAY horizontal
   *  2. 2D_INTEGER_ARRAY vertical
   */
  
  int tspGrid(vector<vector<int>> horizontal, vector<vector<int>> vertical) {
    int m = (int)horizontal.size();
    if (m == 0) {
        return 0;
    }
    int n = (int)horizontal[0].size() + 1;
    if ((m * n) % 2 == 1) {
        return 0;
    }
    int h = m;
    int w = n;
    vector<vector<int>> H = horizontal;
    vector<vector<int>> V = vertical;
    if (n > m) {
        h = n;
        w = m;
        H.assign(h, vector<int>(w - 1, 0));
        V.assign(h - 1, vector<int>(w, 0));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j + 1 < n; j++) {
                V[j][i] = horizontal[i][j];
            }
        }
        for (int i = 0; i + 1 < m; i++) {
            for (int j = 0; j < n; j++) {
                H[j][i] = vertical[i][j];
            }
        }
    }
    if (w == 1) {
        return 0;
    }
    auto canonicalize = [&](vector<int>& a) {
        int mp[16];
        for (int i = 0; i < 16; i++) {
            mp[i] = -1;
        }
        int nxt = 1;
        for (size_t i = 0; i < a.size(); i++) {
            if (a[i] != 0) {
                if (mp[a[i]] == -1) {
                    mp[a[i]] = nxt++;
                }
                a[i] = mp[a[i]];
            }
        }
    };
    auto encode = [&](vector<int>& a) -> string {
        string s;
        s.resize(a.size());
        for (size_t i = 0; i < a.size(); i++) {
            s[i] = (char)a[i];
        }
        return s;
    };
    unordered_map<string, int> cur;
    unordered_map<string, int> nxtMap;
    vector<int> initState(w + 1, 0);
    cur[encode(initState)] = 0;
    for (int r = 0; r < h; r++) {
        for (int c = 0; c < w; c++) {
            nxtMap.clear();
            bool isLast = (r == h - 1 && c == w - 1);
            for (auto& kv : cur) {
                const string& key = kv.first;
                int cost = kv.second;
                vector<int> plug(w, 0);
                for (int j = 0; j < w; j++) {
                    plug[j] = (unsigned char)key[j];
                }
                int left = (unsigned char)key[w];
                int up = plug[c];
                for (int down = 0; down <= 1; down++) {
                    for (int right = 0; right <= 1; right++) {
                        if (r == h - 1 && down) {
                            continue;
                        }
                        if (c == w - 1 && right) {
                            continue;
                        }
                        int deg = (up ? 1 : 0) + (left ? 1 : 0) + down + right;
                        if (deg != 2) {
                            continue;
                        }
                        vector<int> nplug = plug;
                        int nleft = 0;
                        int add = 0;
                        bool ok = true;
                        if (up == 0 && left == 0) {
                            int mx = 0;
                            for (int j = 0; j < w; j++) {
                                if (plug[j] > mx) {
                                    mx = plug[j];
                                }
                            }
                            int nl = mx + 1;
                            nplug[c] = nl;
                            nleft = nl;
                            add = V[r][c] + H[r][c];
                        } else if (up != 0 && left == 0) {
                            if (down) {
                                nplug[c] = up;
                                nleft = 0;
                                add = V[r][c];
                            } else {
                                nplug[c] = 0;
                                nleft = up;
                                add = H[r][c];
                            }
                        } else if (up == 0 && left != 0) {
                            if (down) {
                                nplug[c] = left;
                                nleft = 0;
                                add = V[r][c];
                            } else {
                                nplug[c] = 0;
                                nleft = left;
                                add = H[r][c];
                            }
                        } else {
                            if (up == left) {
                                if (!isLast) {
                                    ok = false;
                                } else {
                                    for (int j = 0; j < w; j++) {
                                        if (j != c && plug[j] != 0) {
                                            ok = false;
                                        }
                                    }
                                    nplug[c] = 0;
                                    nleft = 0;
                                }
                            } else {
                                nplug[c] = 0;
                                nleft = 0;
                                for (int j = 0; j < w; j++) {
                                    if (nplug[j] == left) {
                                        nplug[j] = up;
                                    }
                                }
                            }
                        }
                        if (!ok) {
                            continue;
                        }
                        vector<int> state(w + 1, 0);
                        for (int j = 0; j < w; j++) {
                            state[j] = nplug[j];
                        }
                        state[w] = nleft;
                        canonicalize(state);
                        string nkey = encode(state);
                        int ncost = cost + add;
                        auto it = nxtMap.find(nkey);
                        if (it == nxtMap.end() || ncost < it->second) {
                            nxtMap[nkey] = ncost;
                        }
                    }
                }
            }
            cur.swap(nxtMap);
            if (cur.empty()) {
                return 0;
            }
        }
    }
    vector<int> emptyState(w + 1, 0);
    auto it = cur.find(encode(emptyState));
    if (it == cur.end()) {
        return 0;
    }
    return it->second;
  }

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int m = stoi(first_multiple_input[0]);

    int n = stoi(first_multiple_input[1]);

    vector<vector<int>> horizontal(m);

    for (int i = 0; i < m; i++) {
        horizontal[i].resize(n - 1);

        string horizontal_row_temp_temp;
        getline(cin, horizontal_row_temp_temp);

        vector<string> horizontal_row_temp = split(rtrim(horizontal_row_temp_temp));

        for (int j = 0; j < n - 1; j++) {
            int horizontal_row_item = stoi(horizontal_row_temp[j]);

            horizontal[i][j] = horizontal_row_item;
        }
    }

    vector<vector<int>> vertical(m - 1);

    for (int i = 0; i < m - 1; i++) {
        vertical[i].resize(n);

        string vertical_row_temp_temp;
        getline(cin, vertical_row_temp_temp);

        vector<string> vertical_row_temp = split(rtrim(vertical_row_temp_temp));

        for (int j = 0; j < n; j++) {
            int vertical_row_item = stoi(vertical_row_temp[j]);

            vertical[i][j] = vertical_row_item;
        }
    }

    int result = tspGrid(horizontal, vertical);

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
