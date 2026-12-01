#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'specialSubCubes' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts INTEGER_ARRAY cube as parameter.
 */

vector<int> specialSubCubes(vector<int> cube) {
    int total = (int)cube.size();
    int n = 1;
    while (n * n * n < total) {
        n++;
    }
    vector<int> answer(n, 0);
    vector<int> cur = cube;
    int curSize = n;
    for (int i = 0; i < total; i++) {
        if (cur[i] == 1) {
            answer[0]++;
        }
    }
    for (int s = 2; s <= n; s++) {
        int nxtSize = n - s + 1;
        vector<int> nxt(nxtSize * nxtSize * nxtSize, 0);
        for (int x = 0; x < nxtSize; x++) {
            for (int y = 0; y < nxtSize; y++) {
                for (int z = 0; z < nxtSize; z++) {
                    int best = 0;
                    for (int dx = 0; dx <= 1; dx++) {
                        for (int dy = 0; dy <= 1; dy++) {
                            for (int dz = 0; dz <= 1; dz++) {
                                int idx = ((x + dx) * curSize + (y + dy)) * curSize + (z + dz);
                                if (cur[idx] > best) {
                                    best = cur[idx];
                                }
                            }
                        }
                    }
                    int nidx = (x * nxtSize + y) * nxtSize + z;
                    nxt[nidx] = best;
                    if (best == s) {
                        answer[s - 1]++;
                    }
                }
            }
        }
        cur = nxt;
        curSize = nxtSize;
    }
    return answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        string cube_temp_temp;
        getline(cin, cube_temp_temp);

        vector<string> cube_temp = split(rtrim(cube_temp_temp));

        vector<int> cube(n * n * n);

        for (int i = 0; i < n * n * n; i++) {
            int cube_item = stoi(cube_temp[i]);

            cube[i] = cube_item;
        }

        vector<int> result = specialSubCubes(cube);

        for (size_t i = 0; i < result.size(); i++) {
            fout << result[i];

            if (i != result.size() - 1) {
                fout << " ";
            }
        }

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
