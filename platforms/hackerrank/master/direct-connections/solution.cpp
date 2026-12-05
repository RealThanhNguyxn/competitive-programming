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

long long solve(vector<int> arr, vector<int> pop) {
    int n = arr.size();
    vector<pair<int, int>> cities;
    for (int i = 0; i < n; i++) {
        cities.push_back(make_pair(arr[i], pop[i]));
    }
    sort(cities.begin(), cities.end());
    const int PMAX = 10000;
    const long long MOD = 1000000007LL;
    vector<long long> bitCnt(PMAX + 2, 0);
    vector<long long> bitSumX(PMAX + 2, 0);
    vector<long long> bitSumP(PMAX + 2, 0);
    vector<long long> bitSumPX(PMAX + 2, 0);
    function<void(vector<long long> &, int, long long)> bitAdd = [](vector<long long> &bit, int idx, long long val) {
        int size = bit.size();
        while (idx < size) {
            bit[idx] += val;
            idx += idx & (-idx);
        }
    };
    function<long long(vector<long long> &, int)> bitSum = [](vector<long long> &bit, int idx) {
        long long sum = 0;
        while (idx > 0) {
            sum += bit[idx];
            idx -= idx & (-idx);
        }
        return sum;
    };
    long long totalCnt = 0;
    long long totalP = 0;
    long long totalPX = 0;
    long long ans = 0;
    for (int i = 0; i < n; i++) {
        long long x = cities[i].first;
        int p = cities[i].second;
        long long cntLe = bitSum(bitCnt, p);
        long long sumXLe = bitSum(bitSumX, p);
        long long sumPLe = bitSum(bitSumP, p);
        long long sumPXLe = bitSum(bitSumPX, p);
        long long contrib1 = (long long)p * (cntLe * x - sumXLe);
        long long sumPGt = totalP - sumPLe;
        long long sumPXGt = totalPX - sumPXLe;
        long long contrib2 = x * sumPGt - sumPXGt;
        ans = (ans + contrib1 % MOD + contrib2 % MOD) % MOD;
        bitAdd(bitCnt, p, 1);
        bitAdd(bitSumX, p, x);
        bitAdd(bitSumP, p, p);
        bitAdd(bitSumPX, p, (long long)p * x);
        totalCnt += 1;
        totalP += p;
        totalPX += (long long)p * x;
    }
    ans = ans % MOD;
    if (ans < 0) {
        ans += MOD;
    }
    return ans;
}

int main(){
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

        string pop_temp_temp;
        getline(cin, pop_temp_temp);

        vector<string> pop_temp = split(rtrim(pop_temp_temp));

        vector<int> pop(arr_count);

        for (int i = 0; i < arr_count; i++) {
            int pop_item = stoi(pop_temp[i]);

            pop[i] = pop_item;
        }

        long long result = solve(arr, pop);

        fout << result << "\n";
    }

    fout.close();

    return 0;}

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
