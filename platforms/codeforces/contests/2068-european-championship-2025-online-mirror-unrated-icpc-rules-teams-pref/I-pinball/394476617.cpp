#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

const int ESCAPE = -1;
const int dr[4] = {-1, 1, 0, 0}; // 0: U, 1: D, 2: L, 3: R
const int dc[4] = {0, 0, -1, 1};
const char dir_char[4] = {'U', 'D', 'L', 'R'};

inline int reflect_dir(int d, char c) {
    if (c == '\\') return d ^ 2; // U(0)<->L(2), D(1)<->R(3)
    if (c == '/')  return d ^ 3; // U(0)<->R(3), D(1)<->L(2)
    return d;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int h, w;
    if (!(cin >> h >> w)) return 0;

    vector<string> grid(h);
    int sr = -1, sc = -1;
    for (int r = 0; r < h; ++r) {
        cin >> grid[r];
        for (int c = 0; c < w; ++c) {
            if (grid[r][c] == 'S') {
                sr = r;
                sc = c;
            }
        }
    }

    int total_states = 4 * h * w;
    vector<int> next_state(total_states, ESCAPE);

    auto get_rev = [&](int u) -> int {
        int cell = u >> 2;
        int d = u & 3;
        int r = cell / w, c = cell % w;
        int d_out = reflect_dir(d, grid[r][c]);
        return (cell << 2) | (d_out ^ 1);
    };

    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
            if (grid[r][c] == '#') continue;
            int cell = r * w + c;
            for (int d = 0; d < 4; ++d) {
                int u = (cell << 2) | d;
                int d_out = reflect_dir(d, grid[r][c]);
                int nr = r + dr[d_out];
                int nc = c + dc[d_out];
                if (nr < 0 || nr >= h || nc < 0 || nc >= w) {
                    next_state[u] = ESCAPE;
                } else if (grid[nr][nc] == '#') {
                    next_state[u] = (cell << 2) | (d_out ^ 1);
                } else {
                    next_state[u] = ((nr * w + nc) << 2) | d_out;
                }
            }
        }
    }

    auto get_prev = [&](int u) -> int {
        int rev_u = get_rev(u);
        int nxt = next_state[rev_u];
        if (nxt == ESCAPE) return ESCAPE;
        return get_rev(nxt);
    };

    vector<int> comp_id(total_states, -1);
    vector<bool> can_escape;
    int num_comps = 0;

    auto trace_line = [&](int start_u, int cid) {
        int cur = start_u;
        while (cur != ESCAPE && comp_id[cur] == -1) {
            comp_id[cur] = cid;
            if (next_state[cur] == ESCAPE) {
                can_escape[cid] = true;
                break;
            }
            cur = next_state[cur];
        }
        cur = get_prev(start_u);
        while (cur != ESCAPE && comp_id[cur] == -1) {
            comp_id[cur] = cid;
            cur = get_prev(cur);
        }
    };

    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
            if (grid[r][c] == '#') continue;
            int cell = r * w + c;
            for (int d = 0; d < 4; ++d) {
                int u = (cell << 2) | d;
                if (comp_id[u] == -1) {
                    can_escape.push_back(false);
                    trace_line(u, num_comps);
                    int rev_u = get_rev(u);
                    if (comp_id[rev_u] == -1) {
                        trace_line(rev_u, num_comps);
                    }
                    num_comps++;
                }
            }
        }
    }

    int s_cell = sr * w + sc;
    int c_vert = comp_id[(s_cell << 2) | 0];
    int c_horiz = comp_id[(s_cell << 2) | 2];

    // Case k = 0: No walls need to be destroyed
    if (can_escape[c_vert] || can_escape[c_horiz]) {
        cout << "YES\n";
        if (can_escape[c_vert]) {
            cout << dir_char[0] << "\n0\n";
        } else {
            cout << dir_char[2] << "\n0\n";
        }
        return 0;
    }

    // Build the component adjacency graph in CSR / linked-list format
    vector<int> head(num_comps, -1);
    vector<int> to, edge_wall, nxt;

    auto add_edge = [&](int u, int v, int wall_cell) {
        to.push_back(v);
        edge_wall.push_back(wall_cell);
        nxt.push_back(head[u]);
        head[u] = (int)to.size() - 1;
    };

    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
            if (grid[r][c] == '\\' || grid[r][c] == '/') {
                int cell = r * w + c;
                int c0 = comp_id[(cell << 2) | 0]; // Corner with U
                int c1 = comp_id[(cell << 2) | 1]; // Corner with D
                if (c0 != c1) {
                    add_edge(c0, c1, cell);
                    add_edge(c1, c0, cell);
                }
            }
        }
    }

    // BFS to find the shortest path of components to any escaping component
    vector<int> dist(num_comps, -1);
    vector<int> parent_comp(num_comps, -1);
    vector<int> parent_wall(num_comps, -1);
    queue<int> q;

    dist[c_vert] = 0;
    q.push(c_vert);
    if (c_horiz != c_vert) {
        dist[c_horiz] = 0;
        q.push(c_horiz);
    }

    int end_comp = -1;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (can_escape[u]) {
            end_comp = u;
            break;
        }
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                parent_comp[v] = u;
                parent_wall[v] = edge_wall[e];
                q.push(v);
            }
        }
    }

    if (end_comp == -1) {
        cout << "NO\n";
        return 0;
    }

    // Reconstruct the component path C_1 -> C_2 -> ... -> C_{k+1}
    vector<int> comps;
    vector<int> walls;
    for (int cur = end_comp; cur != -1; cur = parent_comp[cur]) {
        comps.push_back(cur);
        if (parent_wall[cur] != -1) {
            walls.push_back(parent_wall[cur]);
        }
    }
    reverse(comps.begin(), comps.end());
    reverse(walls.begin(), walls.end());

    int k = walls.size();
    vector<int> chosen_u(k); // chosen_u[i] is the state at walls[i] in C_{i+1}
    vector<int> target_x(k); // target_x[i] is the state at walls[i] in C_i where walls[i] is destroyed
    vector<long long> step_count(k, 0);

    // 1. Determine the exit orientation in C_{k+1} at wall w_k
    {
        int w_cell = walls[k - 1];
        int u1 = -1;
        for (int d = 0; d < 4; ++d) {
            int st = (w_cell << 2) | d;
            if (comp_id[st] == comps[k]) {
                u1 = st;
                break;
            }
        }
        int u2 = get_rev(u1);

        int cur = next_state[u1];
        while (cur != ESCAPE && cur != u1 && cur != u2) {
            cur = next_state[cur];
        }
        chosen_u[k - 1] = (cur == ESCAPE) ? u1 : u2;

        int r = w_cell / w, c = w_cell % w;
        int d_u = chosen_u[k - 1] & 3;
        int d_x = reflect_dir(d_u, grid[r][c]);
        target_x[k - 1] = (w_cell << 2) | d_x;
    }

    // 2. Work backwards through C_k, C_{k-1}, ..., C_2
    for (int i = k - 1; i >= 1; --i) {
        int w_prev = walls[i - 1];
        int u1 = -1;
        for (int d = 0; d < 4; ++d) {
            int st = (w_prev << 2) | d;
            if (comp_id[st] == comps[i]) {
                u1 = st;
                break;
            }
        }
        int u2 = get_rev(u1);
        int tx = target_x[i];

        int cur = next_state[u1];
        long long steps = 1;
        while (cur != tx && cur != u1 && cur != u2) {
            cur = next_state[cur];
            steps++;
        }

        if (cur == tx) {
            chosen_u[i - 1] = u1;
            step_count[i] = steps;
        } else {
            chosen_u[i - 1] = u2;
            cur = next_state[u2];
            steps = 1;
            while (cur != tx) {
                cur = next_state[cur];
                steps++;
            }
            step_count[i] = steps;
        }

        int r = w_prev / w, c = w_prev % w;
        int d_u = chosen_u[i - 1] & 3;
        int d_x = reflect_dir(d_u, grid[r][c]);
        target_x[i - 1] = (w_prev << 2) | d_x;
    }

    // 3. Determine initial direction d_0 and steps in C_1 from S to target_x[0]
    int s1 = (comps[0] == c_vert) ? ((s_cell << 2) | 0) : ((s_cell << 2) | 2);
    int s2 = get_rev(s1);
    int tx0 = target_x[0];
    int start_state = -1;

    {
        int cur = next_state[s1];
        long long steps = 1;
        while (cur != tx0 && cur != s1 && cur != s2) {
            cur = next_state[cur];
            steps++;
        }
        if (cur == tx0) {
            start_state = s1;
            step_count[0] = steps;
        } else {
            start_state = s2;
            cur = next_state[s2];
            steps = 1;
            while (cur != tx0) {
                cur = next_state[cur];
                steps++;
            }
            step_count[0] = steps;
        }
    }

    cout << "YES\n";
    cout << dir_char[start_state & 3] << "\n";
    cout << k << "\n";

    long long current_time = 0;
    for (int i = 0; i < k; ++i) {
        current_time += step_count[i];
        int r = walls[i] / w + 1;
        int c = walls[i] % w + 1;
        cout << current_time << " " << r << " " << c << "\n";
    }

    return 0;
}