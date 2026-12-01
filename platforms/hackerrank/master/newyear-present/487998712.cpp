#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);



int main()
{
    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string l_temp_temp;
    getline(cin, l_temp_temp);

    vector<string> l_temp = split(rtrim(l_temp_temp));

    vector<int> l(n);

    for (int i = 0; i < n; i++) {
        int l_item = stoi(l_temp[i]);

        l[i] = l_item;
    }

    sort(l.begin(), l.end());
    vector<int> vals;
    vector<long long> cnt;
    for (int i = 0; i < n; i++) {
        if (!vals.empty() && vals.back() == l[i]) {
            cnt.back()++;
        } else {
            vals.push_back(l[i]);
            cnt.push_back(1);
        }
    }
    int D = (int)vals.size();
    auto getCount = [&](int v) -> long long {
        int lo = 0;
        int hi = D - 1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (vals[mid] == v) {
                return cnt[mid];
            } else if (vals[mid] < v) {
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        return 0;
    };
    bool needTriples = false;
    for (int i = 0; i < D; i++) {
        if (cnt[i] >= 3) {
            needTriples = true;
        }
    }
    unordered_map<int, long long> pairSum;
    if (needTriples) {
        pairSum.reserve(1 << 21);
        for (int i = 0; i < D; i++) {
            for (int j = i; j < D; j++) {
                int s = vals[i] + vals[j];
                long long add = 0;
                if (i == j) {
                    add = cnt[i] * (cnt[i] - 1) / 2;
                } else {
                    add = cnt[i] * cnt[j];
                }
                if (add > 0) {
                    pairSum[s] += add;
                }
            }
        }
    }
    long long ans = 0;
    for (int si = 0; si < D; si++) {
        int S = vals[si];
        long long cS = cnt[si];
        if (cS >= 2) {
            long long W = 0;
            long long sumSq = 0;
            long long sameType = 0;
            int i = 0;
            int j = si - 1;
            while (i < j) {
                int sum = vals[i] + vals[j];
                if (sum == S) {
                    long long cx = cnt[i];
                    long long cy = cnt[j];
                    long long w = cx * cy;
                    W += w;
                    sumSq += w * w;
                    sameType += cx * (cx - 1) / 2 * (cy * (cy - 1) / 2);
                    i++;
                    j--;
                } else if (sum < S) {
                    i++;
                } else {
                    j--;
                }
            }
            long long P2 = (W * W - sumSq) / 2 + sameType;
            if (S % 2 == 0) {
                long long cm = getCount(S / 2);
                if (cm >= 2) {
                    long long wmid = cm * (cm - 1) / 2;
                    P2 += wmid * W;
                    P2 += cm * (cm - 1) * (cm - 2) * (cm - 3) / 24;
                }
            }
            ans += cS * (cS - 1) / 2 * P2;
        }
        if (cS >= 3) {
            long long sum = 0;
            for (int i = 0; i < D; i++) {
                int v = vals[i];
                long long ps = 0;
                auto it = pairSum.find(S - v);
                if (it != pairSum.end()) {
                    ps = it->second;
                }
                long long c2 = getCount(S - 2 * v);
                long long term = ps - c2;
                if (S == 3 * v) {
                    term += 1;
                }
                sum += cnt[i] * term;
            }
            long long T3 = sum / 3;
            ans += cS * (cS - 1) * (cS - 2) / 6 * T3;
        }
    }
    cout << ans << "\n";
    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
        s.end()
    );

    return s;
}

vector<string> split(const string &str) {
    vector<string> tokens;

    string::size_type start = 0;
    string::size_type end = 0;

    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));

        start = end + 1;
    }

    tokens.push_back(str.substr(start));

    return tokens;
}
