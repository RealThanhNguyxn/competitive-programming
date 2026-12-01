#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'computerGame' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY a
 *  2. INTEGER_ARRAY b
 */

int computerGame(vector<int> a, vector<int> b) {
    int n = (int)a.size();
    const int LIM = 31623;
    vector<int> primes;
    vector<char> is_composite(LIM + 1, 0);
    for (int i = 2; i <= LIM; i++) {
        if (!is_composite[i]) {
            primes.push_back(i);
            if ((long long)i * i <= LIM) {
                for (int j = i * i; j <= LIM; j += i) {
                    is_composite[j] = 1;
                }
            }
        }
    }
    auto distinctFactors = [&](int x) {
        vector<int> fac;
        for (size_t i = 0; i < primes.size() && (long long)primes[i] * primes[i] <= x; i++) {
            if (x % primes[i] == 0) {
                fac.push_back(primes[i]);
                while (x % primes[i] == 0) {
                    x /= primes[i];
                }
            }
        }
        if (x > 1) {
            fac.push_back(x);
        }
        return fac;
    };
    unordered_map<int, int> primeId;
    primeId.reserve(1 << 20);
    vector<vector<int>> facA(n);
    vector<vector<int>> facB(n);
    for (int i = 0; i < n; i++) {
        facA[i] = distinctFactors(a[i]);
        for (size_t j = 0; j < facA[i].size(); j++) {
            if (primeId.find(facA[i][j]) == primeId.end()) {
                int id = (int)primeId.size();
                primeId[facA[i][j]] = id;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        facB[i] = distinctFactors(b[i]);
        for (size_t j = 0; j < facB[i].size(); j++) {
            if (primeId.find(facB[i][j]) == primeId.end()) {
                int id = (int)primeId.size();
                primeId[facB[i][j]] = id;
            }
        }
    }
    int P = (int)primeId.size();
    int SRC = 0;
    int SNK = 1 + 2 * n + P;
    struct Dinic {
        struct Edge {
            int to;
            int rev;
            int cap;
        };
        int N;
        vector<vector<Edge>> G;
        vector<int> level;
        vector<int> it;
        Dinic(int n_) : N(n_), G(n_), level(n_), it(n_) {}
        void addEdge(int fr, int to, int cap) {
            Edge a{to, (int)G[to].size(), cap};
            Edge b{fr, (int)G[fr].size(), 0};
            G[fr].push_back(a);
            G[to].push_back(b);
        }
        bool bfs(int s, int t) {
            fill(level.begin(), level.end(), -1);
            queue<int> q;
            level[s] = 0;
            q.push(s);
            while (!q.empty()) {
                int v = q.front();
                q.pop();
                for (size_t i = 0; i < G[v].size(); i++) {
                    Edge &e = G[v][i];
                    if (e.cap > 0 && level[e.to] < 0) {
                        level[e.to] = level[v] + 1;
                        q.push(e.to);
                    }
                }
            }
            return level[t] >= 0;
        }
        int dfs(int v, int t, int f) {
            if (v == t) {
                return f;
            }
            for (int &i = it[v]; i < (int)G[v].size(); i++) {
                Edge &e = G[v][i];
                if (e.cap > 0 && level[v] < level[e.to]) {
                    int d = dfs(e.to, t, min(f, e.cap));
                    if (d > 0) {
                        e.cap -= d;
                        G[e.to][e.rev].cap += d;
                        return d;
                    }
                }
            }
            return 0;
        }
        int maxflow(int s, int t) {
            int flow = 0;
            while (bfs(s, t)) {
                fill(it.begin(), it.end(), 0);
                int f;
                while ((f = dfs(s, t, 1 << 30)) > 0) {
                    flow += f;
                }
            }
            return flow;
        }
    };
    Dinic dinic(SNK + 1);
    for (int i = 0; i < n; i++) {
        dinic.addEdge(SRC, 1 + i, 1);
        for (size_t j = 0; j < facA[i].size(); j++) {
            dinic.addEdge(1 + i, 1 + n + primeId[facA[i][j]], 1);
        }
    }
    for (int i = 0; i < n; i++) {
        dinic.addEdge(1 + n + P + i, SNK, 1);
        for (size_t j = 0; j < facB[i].size(); j++) {
            dinic.addEdge(1 + n + primeId[facB[i][j]], 1 + n + P + i, 1);
        }
    }
    return dinic.maxflow(SRC, SNK);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string a_temp_temp;
    getline(cin, a_temp_temp);

    vector<string> a_temp = split(rtrim(a_temp_temp));

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        int a_item = stoi(a_temp[i]);

        a[i] = a_item;
    }

    string b_temp_temp;
    getline(cin, b_temp_temp);

    vector<string> b_temp = split(rtrim(b_temp_temp));

    vector<int> b(n);

    for (int i = 0; i < n; i++) {
        int b_item = stoi(b_temp[i]);

        b[i] = b_item;
    }

    int result = computerGame(a, b);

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
