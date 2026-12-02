#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'kFactorization' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER_ARRAY A
 */

vector<int> kFactorization(int n, vector<int> A) {
    if (n == 1) {
        return vector<int>{1};
    }
    map<long long, int> distFrom;
    map<long long, int> distTo;
    queue<long long> q;
    distFrom[1] = 0;
    q.push(1);
    while (!q.empty()) {
        long long cur = q.front();
        q.pop();
        for (int i = 0; i < (int)A.size(); i++) {
            long long nxt = cur * (long long)A[i];
            if (nxt > n) {
                continue;
            }
            if (n % nxt != 0) {
                continue;
            }
            if (distFrom.find(nxt) == distFrom.end()) {
                distFrom[nxt] = distFrom[cur] + 1;
                q.push(nxt);
            }
        }
    }
    if (distFrom.find(n) == distFrom.end()) {
        return vector<int>{-1};
    }
    distTo[n] = 0;
    q.push(n);
    while (!q.empty()) {
        long long cur = q.front();
        q.pop();
        for (int i = 0; i < (int)A.size(); i++) {
            if (cur % A[i] != 0) {
                continue;
            }
            long long prv = cur / A[i];
            if (distTo.find(prv) == distTo.end()) {
                distTo[prv] = distTo[cur] + 1;
                q.push(prv);
            }
        }
    }
    vector<int> path;
    long long cur = 1;
    path.push_back(1);
    while (cur != n) {
        long long best = -1;
        for (int i = 0; i < (int)A.size(); i++) {
            long long nxt = cur * (long long)A[i];
            if (nxt > n) {
                continue;
            }
            if (n % nxt != 0) {
                continue;
            }
            auto itF = distFrom.find(nxt);
            auto itT = distTo.find(nxt);
            if (itF == distFrom.end() || itT == distTo.end()) {
                continue;
            }
            if (itF->second != distFrom[cur] + 1) {
                continue;
            }
            if (itT->second != distTo[cur] - 1) {
                continue;
            }
            if (best == -1 || nxt < best) {
                best = nxt;
            }
        }
        path.push_back((int)best);
        cur = best;
    }
    return path;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int k = stoi(first_multiple_input[1]);

    string A_temp_temp;
    getline(cin, A_temp_temp);

    vector<string> A_temp = split(rtrim(A_temp_temp));

    vector<int> A(k);

    for (int i = 0; i < k; i++) {
        int A_item = stoi(A_temp[i]);

        A[i] = A_item;
    }

    vector<int> result = kFactorization(n, A);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

        if (i != result.size() - 1) {
            fout << " ";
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
