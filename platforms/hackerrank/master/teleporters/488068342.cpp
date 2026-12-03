#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static const int BUFFER_SIZE = 1 << 20;
    char buffer[BUFFER_SIZE];
    int index, size;
    FastScanner() : index(0), size(0) {}
    inline char next_char() {
        if (index >= size) {
            size = fread(buffer, 1, BUFFER_SIZE, stdin);
            index = 0;
            if (size == 0) return 0;
        }
        return buffer[index++];
    }
    bool next_int(int &out) {
        char c = next_char();
        if (!c) return false;
        while (c < '0' || c > '9') {
            c = next_char();
            if (!c) return false;
        }
        int value = 0;
        while (c >= '0' && c <= '9') {
            value = value * 10 + (c - '0');
            c = next_char();
        }
        out = value;
        return true;
    }
};

struct Query {
    int type;
    int x;
    int y;
};

int main() {
    FastScanner scanner;
    int N, M;
    if (!scanner.next_int(N)) return 0;
    scanner.next_int(M);
    vector<int> A(N + 1);
    for (int i = 1; i <= N; ++i) scanner.next_int(A[i]);
    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < N - 1; ++i) {
        int u, v;
        scanner.next_int(u);
        scanner.next_int(v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<Query> queries(M);
    for (int i = 0; i < M; ++i) {
        scanner.next_int(queries[i].type);
        scanner.next_int(queries[i].x);
        queries[i].y = 0;
        if (queries[i].type == 1) scanner.next_int(queries[i].y);
    }

    // Parent, depth, and binary lifting on the static tree.
    const int LOG = 18;
    vector<array<int, 18>> up(N + 1);
    vector<int> depth(N + 1, 0);
    vector<int> order_by_depth;
    order_by_depth.reserve(N);
    {
        vector<int> parent(N + 1, 0);
        vector<int> stack;
        stack.push_back(1);
        parent[1] = 1;
        up[1].fill(1);
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            order_by_depth.push_back(v);
            for (int to : adj[v]) {
                if (to == parent[v]) continue;
                parent[to] = v;
                depth[to] = depth[v] + 1;
                up[to][0] = v;
                stack.push_back(to);
            }
        }
        for (int k = 1; k < LOG; ++k) {
            for (int v = 1; v <= N; ++v) up[v][k] = up[ up[v][k - 1] ][k - 1];
        }
        sort(order_by_depth.begin(), order_by_depth.end(), [&](int a, int b) {
            return depth[a] < depth[b];
        });
    }

    auto jump_up = [&](int v, int steps) -> int {
        if (steps > depth[v]) steps = depth[v];
        while (steps > 0) {
            int k = __builtin_ctz((unsigned)steps);
            v = up[v][k];
            steps &= steps - 1;
        }
        return v;
    };

    // Sqrt decomposition over queries. jump_to[v] uses block-start
    // strengths and is maintained incrementally; nxt/dist give the
    // first updated vertex on each block-start jump chain.
    const int BLOCK = 550;
    vector<int> jump_to(N + 1);
    vector<int> jump_cur(N + 1);
    for (int v = 1; v <= N; ++v) {
        jump_to[v] = jump_up(v, A[v]);
        jump_cur[v] = jump_to[v];
    }
    vector<int> nxt(N + 1);
    vector<int> dist(N + 1);
    vector<char> is_dirty(N + 1, 0);
    vector<int> dirty_list;
    dirty_list.reserve(BLOCK);
    string output;
    output.reserve(1 << 20);

    for (int block_begin = 0; block_begin < M; block_begin += BLOCK) {
        int block_end = min(M, block_begin + BLOCK);
        dirty_list.clear();
        for (int i = block_begin; i < block_end; ++i) {
            if (queries[i].type == 1 && !is_dirty[queries[i].x]) {
                is_dirty[queries[i].x] = 1;
                dirty_list.push_back(queries[i].x);
            }
        }
        for (int v : order_by_depth) {
            if (v == 1 || is_dirty[v]) {
                nxt[v] = v;
                dist[v] = 0;
            } else {
                int u = jump_to[v];
                nxt[v] = nxt[u];
                dist[v] = dist[u] + 1;
            }
        }
        for (int i = block_begin; i < block_end; ++i) {
            if (queries[i].type == 1) {
                int x = queries[i].x;
                A[x] = queries[i].y;
                jump_cur[x] = jump_up(x, A[x]);
            } else {
                int v = queries[i].x;
                int answer = 0;
                while (v != 1) {
                    answer += dist[v];
                    v = nxt[v];
                    if (v == 1) break;
                    v = jump_cur[v];
                    answer += 1;
                }
                output.append(to_string(answer));
                output.push_back('\n');
            }
        }
        for (int x : dirty_list) {
            is_dirty[x] = 0;
            jump_to[x] = jump_cur[x];
        }
    }

    fwrite(output.data(), 1, output.size(), stdout);
    return 0;
}
