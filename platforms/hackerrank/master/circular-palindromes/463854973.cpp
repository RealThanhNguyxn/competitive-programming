#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <queue>

using namespace std;

struct Event {
    int type;      // 1 for Add, -1 for Remove
    int pq_type;   // 0 for INC, 1 for CONST, 2 for DEC
    int val;
};

const int INC = 0;
const int CONST = 1;
const int DEC = 2;

// Custom fast integer divisions for boundaries handling negative inputs
int div_floor(int a) {
    if (a >= 0) return a / 2;
    return (a - 1) / 2;
}

int div_ceil(int a) {
    if (a >= 0) return (a + 1) / 2;
    return a / 2;
}

int main() {
    // Esport-level Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N;
    if (!(cin >> N)) return 0;
    string S;
    cin >> S;

    string D = S + S;
    string M = "^#";
    for (char c : D) {
        M += c;
        M += '#';
    }
    M += '$';

    int m_len = M.length();
    vector<int> rad(m_len, 0);
    int C = 0, R = 0;
    
    // Standard Manacher's Algorithm in O(N)
    for (int i = 1; i < m_len - 1; i++) {
        int i_mirror = 2 * C - i;
        if (R > i) rad[i] = min(R - i, rad[i_mirror]);
        else rad[i] = 0;
        while (M[i + 1 + rad[i]] == M[i - 1 - rad[i]]) rad[i]++;
        if (i + rad[i] > R) {
            C = i;
            R = i + rad[i];
        }
    }

    vector<vector<Event>> events(N);

    // Lambda to schedule trapezoid events for the sweep line
    auto add_event = [&](int L_start, int L_end, int pq_type, int val) {
        if (L_start <= L_end) {
            if (L_start < N) events[L_start].push_back({1, pq_type, val});
            if (L_end + 1 < N) events[L_end + 1].push_back({-1, pq_type, val});
        }
    };

    // Calculate boundary restrictions for every center
    for (int c = 0; c <= 4 * N - 2; c++) {
        int R_pal = rad[c + 2];
        int L1 = max(0, div_ceil(c - 2 * N + 2));
        int L4 = min(N - 1, div_floor(c));
        
        if (L1 > L4) continue;

        int L2 = div_ceil(R_pal + c - 2 * N + 1);
        int L3 = div_floor(c - R_pal + 1);

        if (L2 <= L3) {
            int L_start, L_end;
            
            L_start = L1;
            L_end = min(L4, L2 - 1);
            add_event(L_start, L_end, INC, 2 * N - 1 - c);

            L_start = max(L1, L2);
            L_end = min(L4, L3);
            add_event(L_start, L_end, CONST, R_pal);

            L_start = max(L1, L3 + 1);
            L_end = L4;
            add_event(L_start, L_end, DEC, c + 1);
        } else {
            // Triangle intersection (Peak is clamped)
            int L_mid = div_floor(c - N + 1);
            
            int L_start, L_end;
            L_start = L1;
            L_end = min(L4, L_mid);
            add_event(L_start, L_end, INC, 2 * N - 1 - c);

            L_start = max(L1, L_mid + 1);
            L_end = L4;
            add_event(L_start, L_end, DEC, c + 1);
        }
    }

    // Lazy Deletion Priority Queues to maintain max in O(log N)
    priority_queue<int> pq[3];
    priority_queue<int> del_pq[3];

    for (int L = 0; L < N; L++) {
        for (const auto& ev : events[L]) {
            if (ev.type == 1) {
                pq[ev.pq_type].push(ev.val);
            } else {
                del_pq[ev.pq_type].push(ev.val);
            }
        }

        int ans = 0;
        
        // Clean up lazy deleted items
        for (int p = 0; p < 3; p++) {
            while (!pq[p].empty() && !del_pq[p].empty() && pq[p].top() == del_pq[p].top()) {
                pq[p].pop();
                del_pq[p].pop();
            }
        }

        // Evaluate max values across the 3 curve components at position L
        if (!pq[INC].empty()) ans = max(ans, pq[INC].top() + 2 * L);
        if (!pq[CONST].empty()) ans = max(ans, pq[CONST].top());
        if (!pq[DEC].empty()) ans = max(ans, pq[DEC].top() - 2 * L);

        cout << ans << "\n";
    }

    return 0;
}
