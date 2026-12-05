#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<string> ans;
    regex re(R"(@gmail\.com$)");

    for (int i = 0; i < N; i++) {
        string firstName, email;
        cin >> firstName >> email;
        if (regex_search(email, re)) ans.push_back(firstName);
    }

    sort(ans.begin(), ans.end());
    for (auto &name : ans) cout << name << "\n";

    return 0;
}
