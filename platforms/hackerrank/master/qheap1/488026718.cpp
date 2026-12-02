#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <set>
using namespace std;


int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int q;
    if (!(cin >> q)) {
        return 0;
    }
    set<long long> heap;
    for (int i = 0; i < q; ++i) {
        int type;
        cin >> type;
        if (type == 1) {
            long long v;
            cin >> v;
            heap.insert(v);
        } else if (type == 2) {
            long long v;
            cin >> v;
            heap.erase(v);
        } else {
            cout << *heap.begin() << endl;
        }
    }
    return 0;
}
