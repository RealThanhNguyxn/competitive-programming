#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'cubeSum' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. STRING_ARRAY operations
 */

vector<long long> cubeSum(int n, vector<string> operations) {
    map<tuple<int, int, int>, long long> mp;
    vector<long long> ans;
    for (int i = 0; i < (int)operations.size(); i++) {
        stringstream ss(operations[i]);
        string type;
        ss >> type;
        if (type == "UPDATE") {
            int x;
            int y;
            int z;
            long long w;
            ss >> x >> y >> z >> w;
            mp[make_tuple(x, y, z)] = w;
        } else {
            int x1;
            int y1;
            int z1;
            int x2;
            int y2;
            int z2;
            ss >> x1 >> y1 >> z1 >> x2 >> y2 >> z2;
            long long sum = 0;
            map<tuple<int, int, int>, long long>::iterator it;
            for (it = mp.begin(); it != mp.end(); it++) {
                int x = get<0>(it->first);
                int y = get<1>(it->first);
                int z = get<2>(it->first);
                if (x >= x1 && x <= x2 && y >= y1 && y <= y2 && z >= z1 && z <= z2) {
                    sum += it->second;
                }
            }
            ans.push_back(sum);
        }
    }
    return ans;
}
int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string T_temp;
    getline(cin, T_temp);

    int T = stoi(ltrim(rtrim(T_temp)));

    for (int T_itr = 0; T_itr < T; T_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int matSize = stoi(first_multiple_input[0]);

        int m = stoi(first_multiple_input[1]);

        vector<string> ops(m);

        for (int i = 0; i < m; i++) {
            string ops_item;
            getline(cin, ops_item);

            ops[i] = ops_item;
        }

        vector<long long> res = cubeSum(matSize, ops);

        for (size_t i = 0; i < res.size(); i++) {
            fout << res[i];

            if (i != res.size() - 1) {
                fout << "\n";
            }        }

        fout << "\n";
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
