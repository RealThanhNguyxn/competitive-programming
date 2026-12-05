#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'minimumAverage' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts 2D_INTEGER_ARRAY customers as parameter.
 */

long long minimumAverage(vector<vector<int>> customers) {
    int n = (int)customers.size();
    if (n == 0) {
        return 0;
    }
    sort(customers.begin(), customers.end(), [](const vector<int> &a, const vector<int> &b) {
        if (a[0] != b[0]) {
            return a[0] < b[0];
        }
        return a[1] < b[1];
    });
    typedef pair<long long, long long> Job;
    priority_queue<Job, vector<Job>, greater<Job>> pq;
    long long cur = 0;
    __int128 total = 0;
    int idx = 0;
    int done = 0;
    while (done < n) {
        if (pq.empty() && idx < n && cur < customers[idx][0]) {
            cur = customers[idx][0];
        }
        while (idx < n && customers[idx][0] <= cur) {
            pq.push(make_pair((long long)customers[idx][1], (long long)customers[idx][0]));
            idx++;
        }
        if (pq.empty()) {
            continue;
        }
        pair<long long, long long> job = pq.top();
        pq.pop();
        cur += job.first;
        total += ( __int128)(cur - job.second);
        done++;
    }
    long long ans = (long long)(total / n);
    return ans;


}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    vector<vector<int>> customers(n);

    for (int i = 0; i < n; i++) {
        customers[i].resize(2);

        string customers_row_temp_temp;
        getline(cin, customers_row_temp_temp);

        vector<string> customers_row_temp = split(rtrim(customers_row_temp_temp));

        for (int j = 0; j < 2; j++) {
            int customers_row_item = stoi(customers_row_temp[j]);

            customers[i][j] = customers_row_item;
        }
    }

    long long result = minimumAverage(customers);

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
