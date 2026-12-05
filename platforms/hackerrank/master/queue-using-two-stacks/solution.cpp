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
    vector<long long> inStack;
    vector<long long> outStack;
    for (int i = 0; i < q; ++i) {
        int type;
        cin >> type;
        if (type == 1) {
            long long x;
            cin >> x;
            inStack.push_back(x);
        } else {
            if (outStack.empty()) {
                while (!inStack.empty()) {
                    outStack.push_back(inStack.back());
                    inStack.pop_back();
                }
            }
            if (type == 2) {
                if (!outStack.empty()) {
                    outStack.pop_back();
                }
            } else {
                cout << outStack.back() << endl;
            }
        }
    }
    return 0;
}
