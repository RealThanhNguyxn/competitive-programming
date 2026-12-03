#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

struct PlugData {
    int width;
    int num_states;
    vector<int> blocks;  // number of blocks in each state
    // transitions[state][col] = list of (new_state, is_new_color)
    vector<vector<vector<pair<int, int>>>> transitions;
};

vector<int> canonicalize(const vector<int> &labels) {
    vector<int> result = labels;
    int mapping[16];
    for (int i = 0; i < 16; ++i) mapping[i] = -2;
    int next_label = 0;
    for (size_t i = 0; i < labels.size(); ++i) {
        if (labels[i] < 0) continue;
        if (mapping[labels[i]] == -2) mapping[labels[i]] = next_label++;
        result[i] = mapping[labels[i]];
    }
    return result;
}

PlugData build_plug(int w) {
    PlugData data;
    data.width = w;
    map<vector<int>, int> index_of;
    vector<vector<int>> states;
    vector<int> start(w, -1);
    index_of[start] = 0;
    states.push_back(start);
    data.blocks.push_back(0);
    data.transitions.emplace_back(w);

    for (size_t head = 0; head < states.size(); ++head) {
        vector<int> labels = states[head];
        int b = data.blocks[head];
        for (int col = 0; col < w; ++col) {
            bool forbidden[16] = {false};
            if (labels[col] >= 0) forbidden[labels[col]] = true;
            if (col > 0 && labels[col - 1] >= 0) forbidden[labels[col - 1]] = true;
            auto add_transition = [&](const vector<int> &next_labels, int is_new) {
                vector<int> canon = canonicalize(next_labels);
                auto it = index_of.find(canon);
                int id;
                if (it == index_of.end()) {
                    id = (int)states.size();
                    index_of[canon] = id;
                    states.push_back(canon);
                    int nb = 0;
                    for (int v : canon) nb = max(nb, v + 1);
                    data.blocks.push_back(nb);
                    data.transitions.emplace_back(w);
                } else {
                    id = it->second;
                }
                data.transitions[head][col].push_back(make_pair(id, is_new));
            };
            for (int block = 0; block < b; ++block) {
                if (forbidden[block]) continue;
                vector<int> next_labels = labels;
                next_labels[col] = block;
                add_transition(next_labels, 0);
            }
            vector<int> next_labels = labels;
            next_labels[col] = b;
            add_transition(next_labels, 1);
        }
    }
    data.num_states = (int)states.size();
    return data;
}

// Chromatic polynomial coefficients for a rows x w grid via plug DP.
vector<long long> chromatic_polynomial(const PlugData &data, int rows) {
    int w = data.width;
    int cells = rows * w;
    int s_count = data.num_states;
    vector<vector<long long>> dp(s_count, vector<long long>(cells + 1, 0));
    vector<vector<long long>> next_dp(s_count, vector<long long>(cells + 1, 0));
    dp[0][0] = 1;
    for (int cell = 0; cell < cells; ++cell) {
        int col = cell % w;
        for (auto &row : next_dp) fill(row.begin(), row.end(), 0);
        for (int s = 0; s < s_count; ++s) {
            int b = data.blocks[s];
            for (const auto &tr : data.transitions[s][col]) {
                int ns = tr.first;
                if (tr.second == 0) {
                    for (int d = 0; d <= cell; ++d) {
                        if (dp[s][d] == 0) continue;
                        next_dp[ns][d] = (next_dp[ns][d] + dp[s][d]) % MOD;
                    }
                } else {
                    // Multiply by (K - b): b colors are present in the frontier.
                    for (int d = 0; d <= cell; ++d) {
                        if (dp[s][d] == 0) continue;
                        next_dp[ns][d + 1] = (next_dp[ns][d + 1] + dp[s][d]) % MOD;
                        next_dp[ns][d] = (next_dp[ns][d] - b * dp[s][d]) % MOD;
                    }
                }
            }
        }
        dp.swap(next_dp);
    }
    vector<long long> poly(cells + 1, 0);
    for (int s = 0; s < s_count; ++s) {
        for (int d = 0; d <= cells; ++d) poly[d] = (poly[d] + dp[s][d]) % MOD;
    }
    for (long long &v : poly) if (v < 0) v += MOD;
    return poly;
}

long long evaluate(const vector<long long> &poly, long long x) {
    long long result = 0;
    for (int i = (int)poly.size() - 1; i >= 0; --i) {
        result = (result * x + poly[i]) % MOD;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int test_cases;
    if (!(cin >> test_cases)) return 0;
    struct Query { int rows, width; long long k; };
    vector<Query> queries(test_cases);
    map<int, PlugData> plug_cache;
    map<pair<int, int>, vector<long long>> poly_cache;
    for (int i = 0; i < test_cases; ++i) {
        long long n, m, k;
        cin >> n >> m >> k;
        int w = (int)min(n, m);
        int rows = (int)max(n, m);
        queries[i] = {rows, w, k};
        if (!poly_cache.count(make_pair(rows, w))) {
            if (!plug_cache.count(w)) plug_cache[w] = build_plug(w);
            poly_cache[make_pair(rows, w)] = chromatic_polynomial(plug_cache[w], rows);
        }
    }
    for (const Query &query : queries) {
        const vector<long long> &poly = poly_cache[make_pair(query.rows, query.width)];
        cout << evaluate(poly, query.k % MOD) << '\n';
    }
    return 0;
}
