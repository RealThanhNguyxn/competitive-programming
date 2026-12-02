#include <bits/stdc++.h>

using namespace std;

vector<string> split_string(string);

/*
 * Complete the solve function below.
 */
int solve(vector<int> t) {
    int n = t.size();
    vector<int> diff(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        int need = t[i];
        if (need == 0) {
            continue;
        }
        int L = i - need + 1;
        int R = i;
        if (L >= 0) {
            diff[L]++;
            diff[R + 1]--;
        } else {
            diff[0]++;
            diff[R + 1]--;
            diff[L + n]++;
            diff[n]--;
        }
    }
    int bad = 0;
    int bestBad = n + 1;
    int bestId = 1;
    for (int x = 0; x < n; ++x) {
        bad += diff[x];
        if (bad < bestBad) {
            bestBad = bad;
            bestId = x + 1;
        }
    }
    return bestId;
    /*
     * Return the ID
     */

}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    int t_count;
    cin >> t_count;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string t_temp_temp;
    getline(cin, t_temp_temp);

    vector<string> t_temp = split_string(t_temp_temp);

    vector<int> t(t_count);

    for (int t_itr = 0; t_itr < t_count; t_itr++) {
        int t_item = stoi(t_temp[t_itr]);

        t[t_itr] = t_item;
    }

    int id = solve(t);

    fout << id << "\n";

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
