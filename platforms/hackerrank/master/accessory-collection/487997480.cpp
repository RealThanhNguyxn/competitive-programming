#include <bits/stdc++.h>

using namespace std;

vector<string> split_string(string);

/*
 * Complete the acessoryCollection function below.
 */
string acessoryCollection(int L, int A, int N, int D) {
    if (D == 1) {
        return to_string((long long)L * A);
    }
    if (A < D) {
        return "SAD";
    }
    long long B = (long long)N - 1;
    long long x = B / (D - 1);
    long long r = B % (D - 1);
    if ((long long)L > (long long)A * x + r) {
        return "SAD";
    }
    long long R = (long long)L - B;
    long long tailTypes = (long long)A - D + 1;
    long long tMin = (R + tailTypes - 1) / tailTypes;
    long long best = 0;
    for (long long t = tMin; t <= x; t++) {
        long long topCost = (long long)A * (B - (long long)(D - 2) * t);
        topCost += t * (long long)(D - 2) * (2LL * A - D + 1) / 2;
        long long full = R / t;
        long long rem = R % t;
        long long tailCost = t * (full * tailTypes - full * (full - 1) / 2);
        tailCost += rem * (tailTypes - full);
        long long total = topCost + tailCost;
        if (total > best) {
            best = total;
        }
    }
    return to_string(best);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    int T;
    cin >> T;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int T_itr = 0; T_itr < T; T_itr++) {
        string LAND_temp;
        getline(cin, LAND_temp);

        vector<string> LAND = split_string(LAND_temp);

        int L = stoi(LAND[0]);

        int A = stoi(LAND[1]);

        int N = stoi(LAND[2]);

        int D = stoi(LAND[3]);

        string result = acessoryCollection(L, A, N, D);

        fout << result << "\n";
    }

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
