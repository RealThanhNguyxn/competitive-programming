#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
   * The function is expected to return a STRING_ARRAY.
   * The function accepts following parameters:
   *  1. INTEGER s
   *  2. INTEGER a
   *  3. 2D_INTEGER_ARRAY links
   *  4. 2D_INTEGER_ARRAY queries
   */
  
  vector<string> solve(int s, int a, vector<vector<int>> links, vector<vector<int>> queries) {
    vector<string> answers;
    int L = (int)links.size();
    struct LCT {
        vector<array<int, 2>> ch;
        vector<int> fa;
        vector<int> rev;
        vector<long long> val;
        vector<long long> sum;
        vector<int> stk;
        LCT() {
            ch.push_back({0, 0});
            fa.push_back(0);
            rev.push_back(0);
            val.push_back(0);
            sum.push_back(0);
        }
        int newNode(long long v) {
            ch.push_back({0, 0});
            fa.push_back(0);
            rev.push_back(0);
            val.push_back(v);
            sum.push_back(v);
            return (int)ch.size() - 1;
        }
        bool isRoot(int x) {
            int f = fa[x];
            return f == 0 || (ch[f][0] != x && ch[f][1] != x);
        }
        void pushup(int x) {
            sum[x] = val[x] + sum[ch[x][0]] + sum[ch[x][1]];
        }
        void applyRev(int x) {
            if (x) {
                swap(ch[x][0], ch[x][1]);
                rev[x] ^= 1;
            }
        }
        void push(int x) {
            if (rev[x]) {
                applyRev(ch[x][0]);
                applyRev(ch[x][1]);
                rev[x] = 0;
            }
        }
        void rotate(int x) {
            int y = fa[x];
            int z = fa[y];
            int dir = (ch[y][1] == x) ? 1 : 0;
            int b = ch[x][dir ^ 1];
            if (!isRoot(y)) {
                ch[z][ch[z][1] == y ? 1 : 0] = x;
            }
            fa[x] = z;
            ch[y][dir] = b;
            if (b) {
                fa[b] = y;
            }
            ch[x][dir ^ 1] = y;
            fa[y] = x;
            pushup(y);
            pushup(x);
        }
        void splay(int x) {
            stk.clear();
            stk.push_back(x);
            for (int i = x; !isRoot(i); i = fa[i]) {
                stk.push_back(fa[i]);
            }
            while (!stk.empty()) {
                push(stk.back());
                stk.pop_back();
            }
            while (!isRoot(x)) {
                int y = fa[x];
                int z = fa[y];
                if (!isRoot(y)) {
                    if ((ch[y][0] == x) ^ (ch[z][0] == y)) {
                        rotate(x);
                    } else {
                        rotate(y);
                    }
                }
                rotate(x);
            }
        }
        void access(int x) {
            int last = 0;
            for (int i = x; i; i = fa[i]) {
                splay(i);
                ch[i][1] = last;
                pushup(i);
                last = i;
            }
            splay(x);
        }
        void makeRoot(int x) {
            access(x);
            applyRev(x);
        }
        int findRoot(int x) {
            access(x);
            while (true) {
                push(x);
                if (ch[x][0]) {
                    x = ch[x][0];
                } else {
                    break;
                }
            }
            splay(x);
            return x;
        }
        void split(int x, int y) {
            makeRoot(x);
            access(y);
        }
        void link(int x, int y) {
            makeRoot(x);
            fa[x] = y;
        }
        void cut(int x, int y) {
            makeRoot(x);
            access(y);
            ch[y][0] = 0;
            fa[x] = 0;
            pushup(y);
        }
        void updateValue(int x, long long v) {
            access(x);
            val[x] = v;
            pushup(x);
        }
    };
    LCT lct;
    vector<unordered_map<int, int>> nodeId(a + 1);
    vector<unordered_map<int, int>> degree(a + 1);
    auto getNode = [&](int admin, int vertex) -> int {
        if (admin >= (int)nodeId.size()) {
            nodeId.resize(admin + 1);
            degree.resize(admin + 1);
        }
        auto it = nodeId[admin].find(vertex);
        if (it != nodeId[admin].end()) {
            return it->second;
        }
        int node = lct.newNode(0);
        nodeId[admin][vertex] = node;
        return node;
    };
    auto getDegree = [&](int admin, int vertex) -> int {
        if (admin >= (int)degree.size()) {
            return 0;
        }
        auto it = degree[admin].find(vertex);
        if (it == degree[admin].end()) {
            return 0;
        }
        return it->second;
    };
    vector<int> linkU(L);
    vector<int> linkV(L);
    vector<int> linkAdmin(L);
    vector<int> linkEdgeNode(L);
    vector<long long> linkDevices(L, 0);
    vector<long long> linkKeys(L);
    vector<int> linkOrder(L);
    for (int i = 0; i < L; i++) {
        int u = links[i][0];
        int v = links[i][1];
        int mn = min(u, v);
        int mx = max(u, v);
        linkKeys[i] = ((long long)mn << 32) | (unsigned int)mx;
        linkOrder[i] = i;
    }
    sort(linkOrder.begin(), linkOrder.end(), [&](int i, int j) {
        return linkKeys[i] < linkKeys[j];
    });
    vector<long long> sortedKeys(L);
    for (int i = 0; i < L; i++) {
        sortedKeys[i] = linkKeys[linkOrder[i]];
    }
    auto findLink = [&](int A, int B) -> int {
        int mn = min(A, B);
        int mx = max(A, B);
        long long key = ((long long)mn << 32) | (unsigned int)mx;
        int idx = (int)(lower_bound(sortedKeys.begin(), sortedKeys.end(), key) - sortedKeys.begin());
        if (idx < L && sortedKeys[idx] == key) {
            return linkOrder[idx];
        }
        return -1;
    };
    for (int i = 0; i < L; i++) {
        int u = links[i][0];
        int v = links[i][1];
        int admin = links[i][2];
        linkU[i] = u;
        linkV[i] = v;
        linkAdmin[i] = admin;
        int edgeNode = lct.newNode(0);
        linkEdgeNode[i] = edgeNode;
        int uNode = getNode(admin, u);
        int vNode = getNode(admin, v);
        lct.link(uNode, edgeNode);
        lct.link(edgeNode, vNode);
        degree[admin][u]++;
        degree[admin][v]++;
    }
    for (int qi = 0; qi < (int)queries.size(); qi++) {
        vector<int> &q = queries[qi];
        if (q.size() < 4) {
            continue;
        }
        int type = q[0];
        if (type == 1) {
            int A = q[1];
            int B = q[2];
            int ai = q[3];
            int id = findLink(A, B);
            if (id == -1) {
                answers.push_back("Wrong link");
                continue;
            }
            if (linkAdmin[id] == ai) {
                answers.push_back("Already controlled link");
                continue;
            }
            if (getDegree(ai, A) >= 2 || getDegree(ai, B) >= 2) {
                answers.push_back("Server overload");
                continue;
            }
            int uNode = getNode(ai, linkU[id]);
            int vNode = getNode(ai, linkV[id]);
            if (lct.findRoot(uNode) == lct.findRoot(vNode)) {
                answers.push_back("Network redundancy");
                continue;
            }
            int oldAdmin = linkAdmin[id];
            int edgeNode = linkEdgeNode[id];
            int oldU = getNode(oldAdmin, linkU[id]);
            int oldV = getNode(oldAdmin, linkV[id]);
            lct.cut(oldU, edgeNode);
            lct.cut(edgeNode, oldV);
            degree[oldAdmin][linkU[id]]--;
            degree[oldAdmin][linkV[id]]--;
            lct.link(uNode, edgeNode);
            lct.link(edgeNode, vNode);
            degree[ai][linkU[id]]++;
            degree[ai][linkV[id]]++;
            linkAdmin[id] = ai;
            answers.push_back("Assignment done");
        } else if (type == 2) {
            int A = q[1];
            int B = q[2];
            int x = q[3];
            int id = findLink(A, B);
            if (id != -1) {
                linkDevices[id] = x;
                lct.updateValue(linkEdgeNode[id], x);
            }
        } else if (type == 3) {
            int A = q[1];
            int B = q[2];
            int ai = q[3];
            int uNode = getNode(ai, A);
            int vNode = getNode(ai, B);
            if (lct.findRoot(uNode) != lct.findRoot(vNode)) {
                answers.push_back("No connection");
            } else {
                lct.split(uNode, vNode);
                long long D = lct.sum[vNode];
                answers.push_back(to_string(D) + " security devices placed");
            }
        }
    }
    return answers;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int s = stoi(first_multiple_input[0]);

    int l = stoi(first_multiple_input[1]);

    int a = stoi(first_multiple_input[2]);

    int t = stoi(first_multiple_input[3]);

    vector<vector<int>> links(l);

    for (int i = 0; i < l; i++) {
        links[i].resize(3);

        string links_row_temp_temp;
        getline(cin, links_row_temp_temp);

        vector<string> links_row_temp = split(rtrim(links_row_temp_temp));

        for (int j = 0; j < 3; j++) {
            int links_row_item = stoi(links_row_temp[j]);

            links[i][j] = links_row_item;
        }
    }

    vector<vector<int>> queries(t);

    for (int i = 0; i < t; i++) {
        queries[i].resize(4);

        string queries_row_temp_temp;
        getline(cin, queries_row_temp_temp);

        vector<string> queries_row_temp = split(rtrim(queries_row_temp_temp));

        for (int j = 0; j < 4; j++) {
            int queries_row_item = stoi(queries_row_temp[j]);

            queries[i][j] = queries_row_item;
        }
    }

    vector<string> result = solve(s, a, links, queries);

    for (size_t i = 0; i < result.size(); i++) {
        fout << result[i];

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
