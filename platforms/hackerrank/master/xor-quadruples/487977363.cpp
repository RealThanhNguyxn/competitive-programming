#include <bits/stdc++.h>

using namespace std;

vector<string> split_string(string);

// Complete the beautifulQuadruples function below.
long long beautifulQuadruples(int a, int b, int c, int d) {
    int limits[4] = {a, b, c, d};
    sort(limits, limits + 4);
    a = limits[0];
    b = limits[1];
    c = limits[2];
    d = limits[3];
    int maxXor = 4096;
    vector<vector<int>> xorCount(c + 2, vector<int>(maxXor, 0));
    vector<long long> suffixPairs(c + 2, 0);
    for (int y = c; y >= 1; y--) {
        xorCount[y] = xorCount[y + 1];
        for (int z = y; z <= d; z++) {
            xorCount[y][y ^ z]++;
        }
        suffixPairs[y] = suffixPairs[y + 1] + (d - y + 1);
    }
    long long answer = 0;
    for (int w = 1; w <= a; w++) {
        for (int x = w; x <= b; x++) {
            int need = w ^ x;
            long long total = suffixPairs[x];
            long long bad = 0;
            if (need < maxXor) {
                bad = xorCount[x][need];
            }
            answer += total - bad;
        }
    }
    return answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string abcd_temp;
    getline(cin, abcd_temp);

    vector<string> abcd = split_string(abcd_temp);

    int a = stoi(abcd[0]);

    int b = stoi(abcd[1]);

    int c = stoi(abcd[2]);

    int d = stoi(abcd[3]);

    long long result = beautifulQuadruples(a, b, c, d);

    fout << result << "\n";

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
