#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'findConnectedComponents' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts LONG_INTEGER_ARRAY d as parameter.
 */

int findConnectedComponents(vector<long> d) {
    vector<unsigned long long> eff;
    int ineff = 0;
    for (size_t i = 0; i < d.size(); i++) {
        unsigned long long v = (unsigned long long)d[i];
        if (__builtin_popcountll(v) >= 2) {
            eff.push_back(v);
        } else {
            ineff++;
        }
    }
    sort(eff.begin(), eff.end(), [](unsigned long long a, unsigned long long b) {
        return __builtin_popcountll(a) > __builtin_popcountll(b);
    });
    int m = (int)eff.size();
    vector<vector<int>> bits(m);
    for (int i = 0; i < m; i++) {
        for (int b = 0; b < 64; b++) {
            if ((eff[i] >> b) & 1ULL) {
                bits[i].push_back(b);
            }
        }
    }
    struct Solver {
        vector<vector<int>> *bits;
        int m;
        int fullComp;
        int parent[64];
        int sz[64];
        int comp;
        struct Change {
            int child;
            int par;
            int parSize;
            bool merged;
        };
        vector<Change> hist;
        long long total;
        int findRoot(int x) {
            while (parent[x] != x) {
                x = parent[x];
            }
            return x;
        }
        void unite(int a, int b) {
            int ra = findRoot(a);
            int rb = findRoot(b);
            if (ra == rb) {
                Change c;
                c.child = -1;
                c.par = -1;
                c.parSize = -1;
                c.merged = false;
                hist.push_back(c);
                return;
            }
            if (sz[ra] > sz[rb]) {
                swap(ra, rb);
            }
            Change c;
            c.child = ra;
            c.par = rb;
            c.parSize = sz[rb];
            c.merged = true;
            hist.push_back(c);
            parent[ra] = rb;
            sz[rb] += sz[ra];
            comp--;
        }
        void applyElem(int idx) {
            for (size_t j = 1; j < (*bits)[idx].size(); j++) {
                unite((*bits)[idx][0], (*bits)[idx][j]);
            }
        }
        void rollback(size_t snap) {
            while (hist.size() > snap) {
                Change c = hist.back();
                hist.pop_back();
                if (c.merged) {
                    parent[c.child] = c.child;
                    sz[c.par] = c.parSize;
                    comp++;
                }
            }
        }
        void dfs(int pos) {
            if (comp == fullComp) {
                total += (long long)comp * (1LL << (m - pos));
                return;
            }
            if (pos == m) {
                total += comp;
                return;
            }
            dfs(pos + 1);
            size_t snap = hist.size();
            applyElem(pos);
            dfs(pos + 1);
            rollback(snap);
        }
    };
    Solver solver;
    solver.bits = &bits;
    solver.m = m;
    solver.comp = 64;
    solver.total = 0;
    for (int i = 0; i < 64; i++) {
        solver.parent[i] = i;
        solver.sz[i] = 1;
    }
    for (int i = 0; i < m; i++) {
        solver.applyElem(i);
    }
    solver.fullComp = solver.comp;
    solver.rollback(0);
    solver.dfs(0);
    long long answer = solver.total * (1LL << ineff);
    return (int)answer;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string d_count_temp;
    getline(cin, d_count_temp);

    int d_count = stoi(ltrim(rtrim(d_count_temp)));

    string d_temp_temp;
    getline(cin, d_temp_temp);

    vector<string> d_temp = split(rtrim(d_temp_temp));

    vector<long> d(d_count);

    for (int i = 0; i < d_count; i++) {
        long d_item = stol(d_temp[i]);

        d[i] = d_item;
    }

    int components = findConnectedComponents(d);

    fout << components << "\n";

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
