#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'hackerrankCity' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts INTEGER_ARRAY A as parameter.
 */

int hackerrankCity(vector<int> A) {
    const long long MOD = 1000000007;
    long long cnt = 1;
    long long sumDist = 0;
    long long cornerDist = 0;
    long long answer = 0;
    for (int i = 0; i < (int)A.size(); i++) {
        long long w = A[i] % MOD;
        long long newAnswer = (4 * answer) % MOD;
        newAnswer = (newAnswer + 12 * cnt % MOD * sumDist) % MOD;
        newAnswer = (newAnswer + 16 * cnt % MOD * cnt % MOD * w) % MOD;
        newAnswer = (newAnswer + 12 * cnt % MOD * w) % MOD;
        newAnswer = (newAnswer + 8 * sumDist) % MOD;
        newAnswer = (newAnswer + w) % MOD;
        long long newSum = (4 * sumDist) % MOD;
        newSum = (newSum + cnt * ((3 * cornerDist + 8 * w) % MOD)) % MOD;
        newSum = (newSum + 2 * cornerDist + 3 * w) % MOD;
        long long newCorner = (2 * cornerDist + 3 * w) % MOD;
        long long newCnt = (4 * cnt + 2) % MOD;
        answer = newAnswer;
        sumDist = newSum;
        cornerDist = newCorner;
        cnt = newCnt;
    }
    return (int)answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string A_count_temp;
    getline(cin, A_count_temp);

    int A_count = stoi(ltrim(rtrim(A_count_temp)));

    string A_temp_temp;
    getline(cin, A_temp_temp);

    vector<string> A_temp = split(rtrim(A_temp_temp));

    vector<int> A(A_count);

    for (int i = 0; i < A_count; i++) {
        int A_item = stoi(A_temp[i]);

        A[i] = A_item;
    }

    int result = hackerrankCity(A);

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
