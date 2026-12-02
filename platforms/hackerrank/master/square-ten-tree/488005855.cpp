#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string Ls;
    string Rs;
    if (!(cin >> Ls)) {
        return 0;
    }
    if (!(cin >> Rs)) {
        return 0;
    }
    int maxN = (int)max(Ls.size(), Rs.size()) + 5;
    vector<int> X(maxN, 0);
    vector<int> B(maxN, 0);
    for (int i = 0; i < (int)Rs.size(); i++) {
        B[i] = Rs[(int)Rs.size() - 1 - i] - '0';
    }
    for (int i = 0; i < (int)Ls.size(); i++) {
        X[i] = Ls[(int)Ls.size() - 1 - i] - '0';
    }
    int borrow = 1;
    for (int i = 0; i < maxN && borrow; i++) {
        int val = X[i] - borrow;
        if (val < 0) {
            val += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        X[i] = val;
    }
    vector<int> rem(maxN, 0);
    int borrow2 = 0;
    for (int i = 0; i < maxN; i++) {
        int val = B[i] - borrow2 - X[i];
        if (val < 0) {
            val += 10;
            borrow2 = 1;
        } else {
            borrow2 = 0;
        }
        rem[i] = val;
    }
    vector<int> E;
    E.push_back(0);
    E.push_back(1);
    int ee = 2;
    while (ee <= maxN) {
        E.push_back(ee);
        if (ee > maxN / 2) {
            break;
        }
        ee *= 2;
    }
    vector<int> resLevel;
    vector<vector<int>> resCount;
    while (true) {
        int D = maxN - 1;
        while (D >= 0 && rem[D] == 0) {
            D--;
        }
        if (D < 0) {
            break;
        }
        D++;
        int z = 0;
        while (z < maxN && X[z] == 0) {
            z++;
        }
        if (z >= maxN) {
            z = maxN + 100;
        }
        int eCand = min(z, D - 1);
        int e = 0;
        int eNext = 1;
        for (int i = 0; i < (int)E.size(); i++) {
            if (E[i] <= eCand) {
                e = E[i];
                if (i + 1 < (int)E.size()) {
                    eNext = E[i + 1];
                } else {
                    eNext = e * 2;
                }
            } else {
                break;
            }
        }
        vector<int> t1;
        if (D > e) {
            t1.assign(D - e, 0);
            for (int i = 0; i < D - e; i++) {
                t1[i] = rem[i + e];
            }
        } else {
            t1.push_back(0);
        }
        while (t1.size() > 1 && t1.back() == 0) {
            t1.pop_back();
        }
        vector<int> t;
        if (eNext > D - 1) {
            t = t1;
        } else {
            vector<int> diff(eNext, 0);
            int borrow3 = 0;
            for (int i = 0; i < eNext; i++) {
                int val = 0 - borrow3 - X[i];
                if (val < 0) {
                    val += 10;
                    borrow3 = 1;
                } else {
                    borrow3 = 0;
                }
                diff[i] = val;
            }
            vector<int> t2;
            if (eNext > e) {
                t2.assign(eNext - e, 0);
                for (int i = 0; i < eNext - e; i++) {
                    t2[i] = diff[i + e];
                }
            } else {
                t2.push_back(0);
            }
            while (t2.size() > 1 && t2.back() == 0) {
                t2.pop_back();
            }
            int cmp = 0;
            if (t1.size() != t2.size()) {
                cmp = (t1.size() < t2.size() ? -1 : 1);
            } else {
                for (int i = (int)t1.size() - 1; i >= 0; i--) {
                    if (t1[i] != t2[i]) {
                        cmp = (t1[i] < t2[i] ? -1 : 1);
                        break;
                    }
                }
            }
            if (cmp <= 0) {
                t = t1;
            } else {
                t = t2;
            }
        }
        int level = 0;
        if (e > 0) {
            level = 1;
            int tmp = e;
            while (tmp > 1) {
                tmp >>= 1;
                level++;
            }
        }
        while (t.size() > 1 && t.back() == 0) {
            t.pop_back();
        }
        if (!resLevel.empty() && resLevel.back() == level) {
            vector<int> &cnt = resCount.back();
            if (cnt.size() < t.size()) {
                cnt.resize(t.size(), 0);
            }
            int carry = 0;
            for (int i = 0; i < (int)cnt.size(); i++) {
                int sum = cnt[i] + carry + (i < (int)t.size() ? t[i] : 0);
                cnt[i] = sum % 10;
                carry = sum / 10;
            }
            while (carry > 0) {
                cnt.push_back(carry % 10);
                carry /= 10;
            }
        } else {
            resLevel.push_back(level);
            resCount.push_back(t);
        }
        int carry = 0;
        for (int i = 0; i + e < maxN; i++) {
            int sum = X[i + e] + carry + (i < (int)t.size() ? t[i] : 0);
            X[i + e] = sum % 10;
            carry = sum / 10;
            if (i >= (int)t.size() && carry == 0) {
                break;
            }
        }
        int borrow4 = 0;
        for (int i = 0; i + e < maxN; i++) {
            int sub = (i < (int)t.size() ? t[i] : 0) + borrow4;
            int val = rem[i + e] - sub;
            if (val < 0) {
                val += 10;
                borrow4 = 1;
            } else {
                borrow4 = 0;
            }
            rem[i + e] = val;
            if (i >= (int)t.size() && borrow4 == 0) {
                break;
            }
        }
    }
    cout << resLevel.size() << "\n";
    for (int i = 0; i < (int)resLevel.size(); i++) {
        cout << resLevel[i] << ' ';
        vector<int> &cnt = resCount[i];
        while (cnt.size() > 1 && cnt.back() == 0) {
            cnt.pop_back();
        }
        for (int j = (int)cnt.size() - 1; j >= 0; j--) {
            cout << cnt[j];
        }
        cout << "\n";
    }
    /* Enter your code here. Read input from STDIN. Print output to STDOUT */   
    return 0;
}
