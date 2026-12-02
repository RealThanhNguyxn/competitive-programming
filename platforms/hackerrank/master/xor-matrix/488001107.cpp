#include <bits/stdc++.h>

using namespace std;

vector<string> split_string(string);

/*
 * Complete the xorMatrix function below.
 */
vector<int> xorMatrix(long m, vector<int> first_row) {
    int n = (int)first_row.size();
    vector<int> row = first_row;
    vector<int> nxt(n);
    long long steps = (long long)m - 1;
    long long shift = 1 % n;
    for (int k = 0; k < 63 && steps > 0; k++) {
        if (steps & 1LL) {
            for (int j = 0; j < n; j++) {
                nxt[j] = row[j] ^ row[(j + shift) % n];
            }
            row.swap(nxt);
        }
        steps >>= 1;
        shift = (shift * 2) % n;
    }
    return row;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string nm_temp;
    getline(cin, nm_temp);

    vector<string> nm = split_string(nm_temp);

    int n = stoi(nm[0]);

    long m = stol(nm[1]);

    string first_row_temp_temp;
    getline(cin, first_row_temp_temp);

    vector<string> first_row_temp = split_string(first_row_temp_temp);

    vector<int> first_row(n);

    for (int first_row_itr = 0; first_row_itr < n; first_row_itr++) {
        int first_row_item = stoi(first_row_temp[first_row_itr]);

        first_row[first_row_itr] = first_row_item;
    }

    vector<int> result = xorMatrix(m, first_row);

    for (int result_itr = 0; result_itr < result.size(); result_itr++) {
        fout << result[result_itr];

        if (result_itr != result.size() - 1) {
            fout << " ";
        }
    }

    fout << "\n";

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
