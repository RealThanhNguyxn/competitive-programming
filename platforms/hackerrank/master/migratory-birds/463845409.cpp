#include <bits/stdc++.h>
using namespace std;

int migratoryBirds(vector<int> arr) {
    // Bird types are from 1 to 5
    vector<int> count(6, 0);

    for (int bird : arr) {
        count[bird]++;
    }

    int maxCount = 0;
    int result = 1;

    for (int i = 1; i <= 5; i++) {
        if (count[i] > maxCount) {
            maxCount = count[i];
            result = i;
        }
        // If same frequency, result stays smaller because we scan from 1 upward
    }

    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << migratoryBirds(arr) << "\n";
    return 0;
}
