#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, d;
    cin >> n >> d;
    vector<long long> a(n + 1), S(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        S[i] = S[i - 1] + a[i];
    }

    auto bad = [&](int A, int B, int C) -> bool {
        // remove B if slope(A,B) >= slope(B,C)
        // (S[B]-S[A])/(B-A) >= (S[C]-S[B])/(C-B)
        return (S[B] - S[A]) * (C - B) >= (S[C] - S[B]) * (B - A);
    };

    auto better_front = [&](int J0, int J1, int i) -> bool {
        // is J1 better than J0 for endpoint i?
        // slope(J1,i) >= slope(J0,i)
        // (S[i]-S[J1])/(i-J1) >= (S[i]-S[J0])/(i-J0)
        return (S[i] - S[J0]) * (i - J1) <= (S[i] - S[J1]) * (i - J0);
    };

    deque<int> hull;
    long long best_num = -1; // numerator of best average
    long long best_den = 1;  // denominator
    int best_l = 1, best_r = d;

    for (int i = d; i <= n; ++i) {
        int j_add = i - d;

        while ((int)hull.size() >= 2 && bad(hull[(int)hull.size() - 2], hull.back(), j_add))
            hull.pop_back();
        hull.push_back(j_add);

        while ((int)hull.size() >= 2 && better_front(hull[0], hull[1], i))
            hull.pop_front();

        int j = hull.front(); // segment is (j+1 .. i)
        long long num = S[i] - S[j];
        long long den = i - j;

        // compare num/den > best_num/best_den  (exact, no floating)
        if (best_num < 0 || num * best_den > best_num * den) {
            best_num = num;
            best_den = den;
            best_l = j + 1;
            best_r = i;
        }
    }

    cout << best_l << " " << best_r << "\n";
    return 0;
}
