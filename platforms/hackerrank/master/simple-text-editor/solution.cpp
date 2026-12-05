#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int q;
    if (!(cin >> q)) {
        return 0;
    }
    string s;
    vector<int> histKind;
    vector<string> histText;
    vector<int> histLen;
    for (int i = 0; i < q; ++i) {
        int type;
        cin >> type;
        if (type == 1) {
            string w;
            cin >> w;
            histKind.push_back(1);
            histText.push_back("");
            histLen.push_back((int)w.length());
            s += w;
        } else if (type == 2) {
            int k;
            cin >> k;
            string deleted = s.substr(s.length() - k);
            histKind.push_back(2);
            histText.push_back(deleted);
            histLen.push_back(k);
            s.erase(s.length() - k);
        } else if (type == 3) {
            int k;
            cin >> k;
            cout << s[k - 1] << endl;
        } else {
            if (!histKind.empty()) {
                int kind = histKind.back();
                string text = histText.back();
                int len = histLen.back();
                histKind.pop_back();
                histText.pop_back();
                histLen.pop_back();
                if (kind == 1) {
                    s.erase(s.length() - len);
                } else {
                    s += text;
                }
            }
        }
    }
    return 0;
}
