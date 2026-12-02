#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'bestSpot' function below.
 *
 * The function accepts following parameters:
 *  1. 2D_INTEGER_ARRAY heights
 *  2. 2D_INTEGER_ARRAY store
 */

void bestSpot(vector<vector<int>> heights, vector<vector<int>> store) {
    int R = (int)heights.size();
    int C = (int)heights[0].size();
    int H = (int)store.size();
    int W = (int)store[0].size();
    vector<vector<long long>> pref(R + 1, vector<long long>(C + 1, 0));
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            long long v = heights[i][j];
            pref[i + 1][j + 1] = v * v + pref[i][j + 1] + pref[i + 1][j] - pref[i][j];
        }
    }
    long long storeSq = 0;
    for (int a = 0; a < H; a++) {
        for (int b = 0; b < W; b++) {
            long long v = store[a][b];
            storeSq += v * v;
        }
    }
    auto fft = [](vector<complex<double>> &a, bool invert) {
        int n = (int)a.size();
        for (int i = 1, j = 0; i < n; i++) {
            int bit = n >> 1;
            for (; j & bit; bit >>= 1) {
                j ^= bit;
            }
            j ^= bit;
            if (i < j) {
                swap(a[i], a[j]);
            }
        }
        for (int len = 2; len <= n; len <<= 1) {
            double ang = 2 * acos(-1.0) / len * (invert ? -1 : 1);
            complex<double> wlen(cos(ang), sin(ang));
            for (int i = 0; i < n; i += len) {
                complex<double> w(1);
                for (int j = 0; j < len / 2; j++) {
                    complex<double> u = a[i + j];
                    complex<double> v = a[i + j + len / 2] * w;
                    a[i + j] = u + v;
                    a[i + j + len / 2] = u - v;
                    w *= wlen;
                }
            }
        }
        if (invert) {
            for (int i = 0; i < n; i++) {
                a[i] /= n;
            }
        }
    };
    auto fft2 = [&fft](vector<vector<complex<double>>> &a, bool invert) {
        int n1 = (int)a.size();
        int n2 = (int)a[0].size();
        for (int i = 0; i < n1; i++) {
            fft(a[i], invert);
        }
        vector<complex<double>> col(n1);
        for (int j = 0; j < n2; j++) {
            for (int i = 0; i < n1; i++) {
                col[i] = a[i][j];
            }
            fft(col, invert);
            for (int i = 0; i < n1; i++) {
                a[i][j] = col[i];
            }
        }
    };
    int n1 = 1;
    while (n1 < R + H - 1) {
        n1 <<= 1;
    }
    int n2 = 1;
    while (n2 < C + W - 1) {
        n2 <<= 1;
    }
    vector<vector<complex<double>>> fa(n1, vector<complex<double>>(n2));
    vector<vector<complex<double>>> fb(n1, vector<complex<double>>(n2));
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            fa[i][j] = heights[i][j];
        }
    }
    for (int a = 0; a < H; a++) {
        for (int b = 0; b < W; b++) {
            fb[a][b] = store[H - 1 - a][W - 1 - b];
        }
    }
    fft2(fa, false);
    fft2(fb, false);
    for (int i = 0; i < n1; i++) {
        for (int j = 0; j < n2; j++) {
            fa[i][j] *= fb[i][j];
        }
    }
    fft2(fa, true);
    long long best = (long long)4e18;
    int bestI = 0;
    int bestJ = 0;
    for (int i = 0; i + H <= R; i++) {
        for (int j = 0; j + W <= C; j++) {
            long long cross = llround(fa[i + H - 1][j + W - 1].real());
            long long sub = pref[i + H][j + W] - pref[i][j + W] - pref[i + H][j] + pref[i][j];
            long long ssd = storeSq + sub - 2 * cross;
            if (ssd < best) {
                best = ssd;
                bestI = i;
                bestJ = j;
            }
        }
    }
    cout << best << "\n";
    cout << bestI + 1 << " " << bestJ + 1 << "\n";
}

int main()
{
    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int r = stoi(first_multiple_input[0]);

    int c = stoi(first_multiple_input[1]);

    vector<vector<int>> heights(r);

    for (int i = 0; i < r; i++) {
        heights[i].resize(c);

        string heights_row_temp_temp;
        getline(cin, heights_row_temp_temp);

        vector<string> heights_row_temp = split(rtrim(heights_row_temp_temp));

        for (int j = 0; j < c; j++) {
            int heights_row_item = stoi(heights_row_temp[j]);

            heights[i][j] = heights_row_item;
        }
    }

    string second_multiple_input_temp;
    getline(cin, second_multiple_input_temp);

    vector<string> second_multiple_input = split(rtrim(second_multiple_input_temp));

    int h = stoi(second_multiple_input[0]);

    int w = stoi(second_multiple_input[1]);

    vector<vector<int>> store(h);

    for (int i = 0; i < h; i++) {
        store[i].resize(w);

        string store_row_temp_temp;
        getline(cin, store_row_temp_temp);

        vector<string> store_row_temp = split(rtrim(store_row_temp_temp));

        for (int j = 0; j < w; j++) {
            int store_row_item = stoi(store_row_temp[j]);

            store[i][j] = store_row_item;
        }
    }

    bestSpot(heights, store);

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
