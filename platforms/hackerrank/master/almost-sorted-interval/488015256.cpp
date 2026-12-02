#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY arr as parameter.
 */

long long solve(vector<int> arr) {
    int n = (int)arr.size();
    long long ans = 0;
    vector<int> st;
    st.reserve(n);
    vector<int> stPG;
    stPG.reserve(n);
    for (int r = 0; r < n; r++) {
        while (!st.empty() && arr[st.back()] > arr[r]) {
            st.pop_back();
        }
        st.push_back(r);
        while (!stPG.empty() && arr[stPG.back()] < arr[r]) {
            stPG.pop_back();
        }
        int pgl = stPG.empty() ? -1 : stPG.back();
        stPG.push_back(r);
        auto it = upper_bound(st.begin(), st.end(), pgl);
        ans += (long long)(st.end() - it);
    }
    return ans;
}

int main(){
    ofstream fout(getenv("OUTPUT_PATH"));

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

    long long result = solve(arr);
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
