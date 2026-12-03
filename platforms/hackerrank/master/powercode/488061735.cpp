#include <bits/stdc++.h>
using namespace std;

struct Node {
    int next[128];
    int link;
    int out;
    Node() : link(0), out(0) {
        memset(next, -1, sizeof(next));
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    string line;
    getline(cin, line);  // consume end of line
    vector<string> codes(n);
    for (int i = 0; i < n; ++i) {
        getline(cin, codes[i]);
        if (!codes[i].empty() && codes[i].back() == '\r') codes[i].pop_back();
    }
    int k;
    cin >> k;
    getline(cin, line);  // consume end of line
    vector<string> keywords;
    keywords.reserve(k);
    for (int i = 0; i < k; ++i) {
        string keyword;
        do {
            if (!getline(cin, keyword)) keyword = "";
            if (!keyword.empty() && keyword.back() == '\r') keyword.pop_back();
        } while (keyword.empty() && !cin.eof());
        keywords.push_back(keyword);
    }

    // Aho-Corasick automaton over ASCII; out[v] = longest keyword ending here.
    vector<Node> trie;
    trie.emplace_back();
    for (size_t i = 0; i < keywords.size(); ++i) {
        const string &word = keywords[i];
        int v = 0;
        for (size_t j = 0; j < word.size(); ++j) {
            unsigned char c = static_cast<unsigned char>(word[j]);
            if (c >= 128) continue;
            if (trie[v].next[c] == -1) {
                trie[v].next[c] = (int)trie.size();
                trie.emplace_back();
            }
            v = trie[v].next[c];
        }
        trie[v].out = max(trie[v].out, (int)word.size());
    }

    queue<int> q;
    for (int c = 0; c < 128; ++c) {
        int child = trie[0].next[c];
        if (child != -1) {
            trie[child].link = 0;
            q.push(child);
        } else {
            trie[0].next[c] = 0;
        }
    }
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        trie[v].out = max(trie[v].out, trie[trie[v].link].out);
        for (int c = 0; c < 128; ++c) {
            int child = trie[v].next[c];
            if (child != -1) {
                trie[child].link = trie[trie[v].link].next[c];
                q.push(child);
            } else {
                trie[v].next[c] = trie[trie[v].link].next[c];
            }
        }
    }

    vector<long long> coins;
    for (size_t i = 0; i < codes.size(); ++i) {
        const string &code = codes[i];
        int len = (int)code.size();
        vector<int> diff(len + 1, 0);
        int state = 0;
        for (int pos = 0; pos < len; ++pos) {
            unsigned char c = static_cast<unsigned char>(code[pos]);
            state = (c < 128) ? trie[state].next[c] : 0;
            int matched = trie[state].out;
            if (matched > 0) {
                int left = pos - matched + 1;
                diff[left] += 1;
                diff[pos + 1] -= 1;
            }
        }
        long long covered = 0;
        int active = 0;
        for (int pos = 0; pos < len; ++pos) {
            active += diff[pos];
            if (active > 0) ++covered;
        }
        long long power = (long long)len - covered;
        if (power > 0) coins.push_back(power);
    }

    if (coins.empty()) {
        cout << -1 << '\n';
        return 0;
    }
    long long g = 0;
    for (size_t i = 0; i < coins.size(); ++i) g = std::__gcd(g, coins[i]);
    if (g != 1) {
        cout << -1 << '\n';
        return 0;
    }

    // Shortest attainable value for each residue modulo the smallest coin.
    long long mod = *min_element(coins.begin(), coins.end());
    const long long INF = (long long)4e18;
    vector<long long> dist((size_t)mod, INF);
    dist[0] = 0;
    using pli = pair<long long, long long>;
    priority_queue<pli, vector<pli>, greater<pli>> pq;
    pq.push(make_pair(0LL, 0LL));
    while (!pq.empty()) {
        pli cur = pq.top();
        pq.pop();
        long long d = cur.first;
        long long r = cur.second;
        if (d != dist[(size_t)r]) continue;
        for (size_t i = 0; i < coins.size(); ++i) {
            long long nr = (r + coins[i]) % mod;
            long long nd = d + coins[i];
            if (nd < dist[(size_t)nr]) {
                dist[(size_t)nr] = nd;
                pq.push(make_pair(nd, nr));
            }
        }
    }
    long long answer = -1;
    for (long long r = 0; r < mod; ++r) answer = max(answer, dist[(size_t)r] - mod);
    cout << answer << '\n';
    return 0;
}
