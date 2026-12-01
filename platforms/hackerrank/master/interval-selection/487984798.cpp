#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'intervalSelection' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts 2D_INTEGER_ARRAY intervals as parameter.
 */

int intervalSelection(vector<vector<int>> intervals) {
    sort(intervals.begin(), intervals.end(), [](const vector<int> &x, const vector<int> &y) {
        if (x[1] != y[1]) {
            return x[1] < y[1];
        }
        return x[0] > y[0];
    });
    long long trackEnd[2] = {0, 0};
    int count = 0;
    for (int i = 0; i < (int)intervals.size(); i++) {
        long long start = intervals[i][0];
        long long finish = intervals[i][1];
        int chosen = -1;
        for (int t = 0; t < 2; t++) {
            if (trackEnd[t] < start) {
                if (chosen == -1 || trackEnd[t] > trackEnd[chosen]) {
                    chosen = t;
                }
            }
        }
        if (chosen != -1) {
            trackEnd[chosen] = finish;
            count++;
        }
    }
    return count;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string s_temp;
    getline(cin, s_temp);

    int s = stoi(ltrim(rtrim(s_temp)));

    for (int s_itr = 0; s_itr < s; s_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        vector<vector<int>> intervals(n);

        for (int i = 0; i < n; i++) {
            intervals[i].resize(2);

            string intervals_row_temp_temp;
            getline(cin, intervals_row_temp_temp);

            vector<string> intervals_row_temp = split(rtrim(intervals_row_temp_temp));

            for (int j = 0; j < 2; j++) {
                int intervals_row_item = stoi(intervals_row_temp[j]);

                intervals[i][j] = intervals_row_item;
            }
        }

        int result = intervalSelection(intervals);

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
