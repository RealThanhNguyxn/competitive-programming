#include <map>
#include <set>
#include <list>
#include <cmath>
#include <ctime>
#include <deque>
#include <queue>
#include <stack>
#include <bitset>
#include <cstdio>
#include <limits>
#include <vector>
#include <cstdlib>
#include <numeric>
#include <sstream>
#include <iostream>
#include <algorithm>
using namespace std;
/* Head ends here */

void median(vector<char> s,vector<int> X) {
    int ops = (int)s.size();
    if (ops == 0) {
        return;
    }
    vector<int> all = X;
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    int m = (int)all.size();
    vector<int> bit(m + 2, 0);
    vector<int> cntVal(m, 0);
    auto bitAdd = [&](int idx, int delta) {
        for (int i = idx; i <= m; i += i & -i) {
            bit[i] += delta;
        }
    };
    auto bitKth = [&](int k) -> int {
        int idx = 0;
        int bitMask = 1;
        while ((bitMask << 1) <= m) {
            bitMask <<= 1;
        }
        for (int step = bitMask; step > 0; step >>= 1) {
            int nextIdx = idx + step;
            if (nextIdx <= m && bit[nextIdx] < k) {
                k -= bit[nextIdx];
                idx = nextIdx;
            }
        }
        return idx + 1;
    };
    int total = 0;
    for (int i = 0; i < ops; i++) {
        char op = s[i];
        int x = X[i];
        int pos = (int)(lower_bound(all.begin(), all.end(), x) - all.begin());
        int idx = pos + 1;
        if (op == 'a') {
            bitAdd(idx, 1);
            cntVal[pos]++;
            total++;
        } else if (op == 'r') {
            if (cntVal[pos] == 0) {
                cout << "Wrong!\n";
                continue;
            }
            bitAdd(idx, -1);
            cntVal[pos]--;
            total--;
        } else {
            continue;
        }
        if (total == 0) {
            cout << "Wrong!\n";
            continue;
        }
        if (total % 2 == 1) {
            int kth = (total + 1) / 2;
            int id = bitKth(kth);
            cout << all[id - 1] << "\n";
        } else {
            int id1 = bitKth(total / 2);
            int id2 = bitKth(total / 2 + 1);
            long long a = all[id1 - 1];
            long long b = all[id2 - 1];
            long long sum = a + b;
            if (sum % 2 == 0) {
                cout << sum / 2 << "\n";
            } else {
                if (sum >= 0) {
                    cout << sum / 2 << ".5\n";
                } else {
                    long long absSum = -sum;
                    cout << "-" << absSum / 2 << ".5\n";
                }
            }
        }
    }

    
    
}
int main(void){

//Helpers for input and output

	int N;
	cin >> N;
	
	vector<char> s;
    vector<int> X;
	char temp;
    int tempint;
	for(int i = 0; i < N; i++){
		cin >> temp >> tempint;
        s.push_back(temp);
        X.push_back(tempint);
	}
	
	median(s,X);
	return 0;
}
