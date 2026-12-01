#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'towerBreakers' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY arr as parameter.
 */

int towerBreakers(vector<int> arr) {
    static vector<int> grundy;
    if (grundy.empty()) {
        int limit = 100000;
        grundy.assign(limit + 1, 0);
        for (int x = 2; x <= limit; x++) {
            bool seen[64] = {false};
            for (int z = 1; z * z <= x; z++) {
                if (x % z == 0) {
                    int y = x / z;
                    if (y % 2 == 1) {
                        seen[grundy[z]] = true;
                    } else {
                        seen[0] = true;
                    }
                    if (y != z && y < x) {
                        if (z % 2 == 1) {
                            seen[grundy[y]] = true;
                        } else {
                            seen[0] = true;
                        }
                    }
                }
            }
            int g = 0;
            while (g < 64 && seen[g]) {
                g++;
            }
            grundy[x] = g;
        }
    }
    int xorsum = 0;
    for (int i = 0; i < (int)arr.size(); i++) {
        xorsum ^= grundy[arr[i]];
    }
    if (xorsum != 0) {
        return 1;
    }
    return 2;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string arr_count_temp;
        getline(cin, arr_count_temp);

        int arr_count = stoi(ltrim(rtrim(arr_count_temp)));

        string arr_temp_temp;
        getline(cin, arr_temp_temp);

        vector<string> arr_temp = split(rtrim(arr_temp_temp));

        vector<int> arr(arr_count);

        for (int i = 0; i < arr_count; i++) {
            int arr_item = stoi(arr_temp[i]);

            arr[i] = arr_item;
        }

        int result = towerBreakers(arr);

        fout << result << "\n";
    }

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
