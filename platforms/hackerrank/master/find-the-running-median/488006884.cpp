#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'runningMedian' function below.
 *
 * The function is expected to return a DOUBLE_ARRAY.
 * The function accepts INTEGER_ARRAY a as parameter.
 */

vector<double> runningMedian(vector<int> a) {
    vector<double> result;
    result.reserve(a.size());
    priority_queue<int> low;
    priority_queue<int, vector<int>, greater<int>> high;
    for (int i = 0; i < (int)a.size(); i++) {
        int x = a[i];
        if (low.empty() || x <= low.top()) {
            low.push(x);
        } else {
            high.push(x);
        }
        if ((int)low.size() > (int)high.size() + 1) {
            int y = low.top();
            low.pop();
            high.push(y);
        } else if ((int)high.size() > (int)low.size()) {
            int y = high.top();
            high.pop();
            low.push(y);
        }
        if ((int)low.size() == (int)high.size()) {
            long long sum = (long long)low.top() + (long long)high.top();
            double med = (double)sum / 2.0;
            result.push_back(med);
        } else {
            double med = (double)low.top();
            result.push_back(med);
        }
    }
    return result;


}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string a_count_temp;
    getline(cin, a_count_temp);

    int a_count = stoi(ltrim(rtrim(a_count_temp)));

    vector<int> a(a_count);

    for (int i = 0; i < a_count; i++) {
        string a_item_temp;
        getline(cin, a_item_temp);

        int a_item = stoi(ltrim(rtrim(a_item_temp)));

        a[i] = a_item;
    }

    vector<double> result = runningMedian(a);

    for (size_t i = 0; i < result.size(); i++) {
        fout << fixed << setprecision(1) << result[i];

        if (i != result.size() - 1) {
            fout << "\n";
        }
    }

    fout << "\n";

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
