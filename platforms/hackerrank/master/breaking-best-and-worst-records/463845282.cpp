#include <bits/stdc++.h>
using namespace std;

vector<int> breakingRecords(vector<int> scores) {
    int max_score = scores[0];
    int min_score = scores[0];
    int max_count = 0;
    int min_count = 0;

    for (int i = 1; i < (int)scores.size(); i++) {
        if (scores[i] > max_score) {
            max_score = scores[i];
            max_count++;
        }
        if (scores[i] < min_score) {
            min_score = scores[i];
            min_count++;
        }
    }

    return {max_count, min_count};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;
    vector<int> scores(n);
    for(int i = 0; i < n; i++) {
        cin >> scores[i];
    }
    
    vector<int> result = breakingRecords(scores);
    cout << result[0] << " " << result[1] << "\n";

    return 0;
}
