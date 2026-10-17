
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    const int M = 1 << N;

    vector<int> A(M);
    vector<char> used(M, false);

    for (int i = 0; i < M; ++i) {
        cin >> A[i];

        if (A[i] == 0) {
            A[i] = -1;
        } else {
            --A[i];
            if (A[i] < 0 || A[i] >= M || used[A[i]]) {
                cout << "NO\n";
                return 0;
            }
            used[A[i]] = true;
        }
    }

    if ((A[0] != -1 && A[0] != 0) ||
        (A[M - 1] != -1 && A[M - 1] != M - 1)) {
        cout << "NO\n";
        return 0;
    }

    if ((A[0] == -1 && used[0]) ||
        (A[M - 1] == -1 && used[M - 1])) {
        cout << "NO\n";
        return 0;
    }

    A[0] = 0;
    A[M - 1] = M - 1;
    used[0] = used[M - 1] = true;

    vector<int> L(M, -1), R(M, M);

    // Cận dưới từ các submask.
    for (int i = 0; i < M; ++i) {
        for (int b = 0; b < N; ++b) {
            if (i & (1 << b)) {
                L[i] = max(L[i], L[i ^ (1 << b)]);
            }
        }

        if (A[i] != -1) {
            if (L[i] >= A[i]) {
                cout << "NO\n";
                return 0;
            }
            L[i] = A[i];
        }
    }

    // Cận trên từ các supermask.
    for (int i = M - 1; i >= 0; --i) {
        for (int b = 0; b < N; ++b) {
            if (!(i & (1 << b))) {
                R[i] = min(R[i], R[i | (1 << b)]);
            }
        }

        if (A[i] != -1) {
            if (R[i] <= A[i]) {
                cout << "NO\n";
                return 0;
            }
            R[i] = A[i];
        }
    }

    // Mỗi phần tử chưa biết tương ứng với một khoảng (L, R).
    vector<array<int, 3>> intervals;
    intervals.reserve(M);

    for (int i = 0; i < M; ++i) {
        if (A[i] == -1) {
            if (L[i] + 1 >= R[i] || L[i] + 1 >= M) {
                cout << "NO\n";
                return 0;
            }
            intervals.push_back({L[i] + 1, R[i], i});
        }
    }

    sort(intervals.begin(), intervals.end());

    // Min-heap theo cận trên R.
    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    size_t ptr = 0;

    for (int x = 0; x < M; ++x) {
        while (ptr < intervals.size() &&
               intervals[ptr][0] == x) {
            pq.push({intervals[ptr][1], intervals[ptr][2]});
            ++ptr;
        }

        if (!pq.empty() && pq.top().first <= x) {
            cout << "NO\n";
            return 0;
        }

        if (!used[x]) {
            if (pq.empty()) {
                cout << "NO\n";
                return 0;
            }

            auto [r, idx] = pq.top();
            pq.pop();

            A[idx] = x;
            used[x] = true;
        }
    }

    if (!pq.empty()) {
        cout << "NO\n";
        return 0;
    }

    cout << "YES\n";

    for (int i = 0; i < M; ++i) {
        int rev = 0;

        for (int b = 0; b < N; ++b) {
            if (i & (1 << b)) {
                rev |= 1 << (N - 1 - b);
            }
        }

        cout << A[rev] + 1 << (i + 1 == M ? '\n' : ' ');
    }

    return 0;
}
