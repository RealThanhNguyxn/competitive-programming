#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);



int main()
{
    string first_multiple_input_temp;
    getline(cin, first_multiple_input_temp);

    vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

    int n = stoi(first_multiple_input[0]);

    int q = stoi(first_multiple_input[1]);
    vector<int> nodes(n);
    for (int i = 0; i < n; i++) {
        cin >> nodes[i];
        int nodes_item = nodes[i];
        nodes[i] = nodes_item;
    }

    vector<vector<int>> edges(n - 1);

    for (int i = 0; i < n - 1; i++) {
        edges[i].resize(2);

        for (int j = 0; j < 2; j++) {
            cin >> edges[i][j];
            int edges_row_item = edges[i][j];
            edges[i][j] = edges_row_item;
        }
    }

    vector<pair<int, int>> queries;
    queries.reserve(q);
    for (int q_itr = 0; q_itr < q; q_itr++) {
        int u = 0;
        int v = 0;
        cin >> u >> v;
        queries.push_back(make_pair(u, v));
    }

    vector<vector<int>> adj(n);
    for (int i = 0; i < (int)edges.size(); i++) {
        int a = edges[i][0] - 1;
        int b = edges[i][1] - 1;
        if (a < 0 || a >= n || b < 0 || b >= n) {
            continue;
        }
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> primesList;
    {
        int lim = 10000;
        vector<bool> isComp(lim + 1, false);
        for (int i = 2; i <= lim; i++) {
            if (!isComp[i]) {
                primesList.push_back(i);
                if ((long long)i * i <= lim) {
                    for (int j = i * i; j <= lim; j += i) {
                        isComp[j] = true;
                    }
                }
            }
        }
    }
    vector<vector<int>> nodeSubs(n);
    vector<vector<int>> nodeSign(n);
    int maxVal = 0;
    for (int i = 0; i < n; i++) {
        if (nodes[i] > maxVal) {
            maxVal = nodes[i];
        }
        int t = nodes[i];
        vector<int> pf;
        for (int pi = 0; pi < (int)primesList.size(); pi++) {
            int p = primesList[pi];
            if ((long long)p * p > t) {
                break;
            }
            if (t % p == 0) {
                pf.push_back(p);
                while (t % p == 0) {
                    t /= p;
                }
            }
        }
        if (t > 1) {
            pf.push_back(t);
        }
        int k = (int)pf.size();
        int total = 1 << k;
        for (int mask = 1; mask < total; mask++) {
            int prod = 1;
            int bits = 0;
            for (int j = 0; j < k; j++) {
                if (mask & (1 << j)) {
                    prod *= pf[j];
                    bits++;
                }
            }
            nodeSubs[i].push_back(prod);
            nodeSign[i].push_back(bits % 2 == 1 ? 1 : -1);
        }
    }
    vector<int> depthArr(n, 0);
    vector<int> tinArr(n, 0);
    vector<int> toutArr(n, 0);
    vector<int> eulerArr(2 * n, 0);
    const int LOGV = 18;
    vector<vector<int>> upTable(LOGV, vector<int>(n, -1));
    int timerVal = 0;
    struct Frame {
        int u;
        int parent;
        int idx;
    };
    vector<Frame> stackVec;
    if (n > 0) {
        stackVec.push_back(Frame{0, -1, 0});
    }
    while (!stackVec.empty()) {
        int u = stackVec.back().u;
        int par = stackVec.back().parent;
        if (stackVec.back().idx == 0) {
            tinArr[u] = timerVal;
            eulerArr[timerVal] = u;
            timerVal++;
        }
        if (stackVec.back().idx < (int)adj[u].size()) {
            int v = adj[u][stackVec.back().idx];
            stackVec.back().idx++;
            if (v == par) {
                continue;
            }
            depthArr[v] = depthArr[u] + 1;
            upTable[0][v] = u;
            stackVec.push_back(Frame{v, u, 0});
        } else {
            toutArr[u] = timerVal;
            eulerArr[timerVal] = u;
            timerVal++;
            stackVec.pop_back();
        }
    }
    for (int k = 1; k < LOGV; k++) {
        for (int v = 0; v < n; v++) {
            int mid = upTable[k - 1][v];
            upTable[k][v] = mid == -1 ? -1 : upTable[k - 1][mid];
        }
    }
    auto getLca = [&](int a, int b) {
        if (depthArr[a] < depthArr[b]) {
            swap(a, b);
        }
        int diff = depthArr[a] - depthArr[b];
        for (int k = 0; k < LOGV; k++) {
            if (diff & (1 << k)) {
                a = upTable[k][a];
            }
        }
        if (a == b) {
            return a;
        }
        for (int k = LOGV - 1; k >= 0; k--) {
            if (upTable[k][a] != upTable[k][b]) {
                a = upTable[k][a];
                b = upTable[k][b];
            }
        }
        return upTable[0][a];
    };
    struct Hilb {
        static long long order(int x, int y, int pw, int rot) {
            if (pw == 0) {
                return 0;
            }
            int h = 1 << (pw - 1);
            int seg = (x < h) ? (y < h ? 0 : 3) : (y < h ? 1 : 2);
            seg = (seg + rot) & 3;
            const int rotateDelta[4] = {3, 0, 0, 1};
            int nx = x & (h - 1);
            int ny = y & (h - 1);
            int nrot = (rot + rotateDelta[seg]) & 3;
            long long subSize = 1LL << (2 * pw - 2);
            long long ans = seg * subSize;
            long long add = order(nx, ny, pw - 1, nrot);
            ans += (seg == 1 || seg == 2) ? add : (subSize - add - 1);
            return ans;
        }
    };
    struct MoQuery {
        int l;
        int r;
        int idx;
        int extra;
        long long ord;
    };
    vector<MoQuery> mqs;
    mqs.reserve(q);
    for (int i = 0; i < q; i++) {
        int u0 = queries[i].first - 1;
        int v0 = queries[i].second - 1;
        if (tinArr[u0] > tinArr[v0]) {
            swap(u0, v0);
        }
        int w = getLca(u0, v0);
        MoQuery mq;
        mq.idx = i;
        if (w == u0) {
            mq.l = tinArr[u0];
            mq.r = tinArr[v0];
            mq.extra = -1;
        } else {
            mq.l = toutArr[u0];
            mq.r = tinArr[v0];
            mq.extra = w;
        }
        mq.ord = Hilb::order(mq.l, mq.r, 17, 0);
        mqs.push_back(mq);
    }
    sort(mqs.begin(), mqs.end(), [](const MoQuery &a, const MoQuery &b) {
        return a.ord < b.ord;
    });
    vector<int> freqArr(maxVal + 1, 0);
    vector<char> inCur(n, 0);
    long long curAns = 0;
    int curSize = 0;
    auto addNode = [&](int node) {
        long long share = 0;
        for (int i = 0; i < (int)nodeSubs[node].size(); i++) {
            share += (long long)nodeSign[node][i] * freqArr[nodeSubs[node][i]];
        }
        curAns += (long long)curSize - share;
        for (int i = 0; i < (int)nodeSubs[node].size(); i++) {
            freqArr[nodeSubs[node][i]]++;
        }
        curSize++;
    };
    auto removeNode = [&](int node) {
        for (int i = 0; i < (int)nodeSubs[node].size(); i++) {
            freqArr[nodeSubs[node][i]]--;
        }
        curSize--;
        long long share = 0;
        for (int i = 0; i < (int)nodeSubs[node].size(); i++) {
            share += (long long)nodeSign[node][i] * freqArr[nodeSubs[node][i]];
        }
        curAns -= (long long)curSize - share;
    };
    auto toggleNode = [&](int node) {
        if (inCur[node]) {
            removeNode(node);
            inCur[node] = 0;
        } else {
            addNode(node);
            inCur[node] = 1;
        }
    };
    vector<long long> answers(q, 0);
    int curL = 0;
    int curR = -1;
    for (int qi = 0; qi < (int)mqs.size(); qi++) {
        int L = mqs[qi].l;
        int R = mqs[qi].r;
        while (curL > L) {
            curL--;
            toggleNode(eulerArr[curL]);
        }
        while (curR < R) {
            curR++;
            toggleNode(eulerArr[curR]);
        }
        while (curL < L) {
            toggleNode(eulerArr[curL]);
            curL++;
        }
        while (curR > R) {
            toggleNode(eulerArr[curR]);
            curR--;
        }
        if (mqs[qi].extra != -1) {
            toggleNode(mqs[qi].extra);
        }
        answers[mqs[qi].idx] = curAns;
        if (mqs[qi].extra != -1) {
            toggleNode(mqs[qi].extra);
        }
    }
    string outStr;
    outStr.reserve(q * 8);
    for (int i = 0; i < q; i++) {
        outStr.append(to_string(answers[i]));
        outStr.push_back('\n');
    }
    cout << outStr;
    if (false) {
        string v_temp;        getline(cin, v_temp);

        int v = stoi(ltrim(rtrim(v_temp)));

        // Write your code here
    }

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
