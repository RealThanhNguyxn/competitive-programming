#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'solve' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. LONG_INTEGER k
 */

vector<int> solve(int n, long k) {
    long long kk = (long long)k - 1;
    const long long INF = 2000000000000000000LL;
    if (n < 5) {
        vector<int> perm(n);
        for (int i = 0; i < n; i++) {
            perm[i] = i;
        }
        vector<vector<int>> good;
        int best = -1;
        do {
            int mn = 0;
            if (n > 1) {
                mn = n;
                for (int i = 0; i + 1 < n; i++) {
                    int d = perm[i] - perm[i + 1];
                    if (d < 0) {
                        d = -d;
                    }
                    if (d < mn) {
                        mn = d;
                    }
                }
            }
            if (mn > best) {
                best = mn;
                good.clear();
                good.push_back(perm);
            } else if (mn == best) {
                good.push_back(perm);
            }
        } while (next_permutation(perm.begin(), perm.end()));
        if (kk >= (long long)good.size()) {
            return vector<int>(1, -1);
        }
        vector<int> ans = good[(size_t)kk];
        for (int i = 0; i < n; i++) {
            ans[i] += 1;
        }
        return ans;
    }
    if (n % 2 == 0) {
        if (kk > 1) {
            return vector<int>(1, -1);
        }
        vector<int> ans(n);
        int h = n / 2;
        for (int i = 0; i < h; i++) {
            if (kk == 0) {
                ans[2 * i] = h - i;
                ans[2 * i + 1] = n - i;
            } else {
                ans[2 * i] = h + 1 + i;
                ans[2 * i + 1] = i + 1;
            }
        }
        return ans;
    }
    auto binaryFunc = [&](vector<int> numsList, long long kb, int iStart) {
        int nB = (int)numsList.size();
        int halfB = nB / 2;
        int HB = halfB + 1;
        vector<int> permB(nB, 0);
        int left = 0;
        int right = nB - 1;
        int testbit = halfB - 1;
        for (int mIdx = iStart; mIdx < iStart + halfB; mIdx++) {
            int bitVal = 0;
            if (testbit >= 0 && testbit < 63 && ((kb >> testbit) & 1LL)) {
                bitVal = 1;
            }
            if (bitVal) {
                permB[right] = numsList[mIdx];
                permB[right - 1] = numsList[(mIdx + HB) % nB];
                right -= 2;
            } else {
                permB[left] = numsList[mIdx];
                permB[left + 1] = numsList[(mIdx + HB) % nB];
                left += 2;
            }
            testbit -= 1;
        }
        permB[left] = numsList[iStart + halfB];
        return permB;
    };
    function<vector<int>(int, long long)> smart;
    smart = [&](int nn, long long kcur) -> vector<int> {
        int half = nn / 2;
        long long lowmid = INF;
        if (half - 1 < 61) {
            lowmid = 1LL << (half - 1);
        }
        long long low = INF;
        if (half - 2 < 61) {
            __int128 v = (__int128)(half + 3) * ((__int128)1 << (half - 2));
            low = v > INF ? INF : (long long)v;
        }
        __int128 total128 = (__int128)(low + lowmid) * 2;
        long long total = total128 > INF ? INF : (long long)total128;
        if (kcur >= total) {
            return vector<int>();
        }
        __int128 lowmidSum128 = (__int128)low + lowmid;
        long long lowmidSum = lowmidSum128 > INF ? INF : (long long)lowmidSum128;
        if (kcur >= lowmidSum) {
            long long mirrored = (long long)((__int128)lowmidSum * 2 - 1 - kcur);
            vector<int> merp = smart(nn, mirrored);
            for (size_t i = 0; i < merp.size(); i++) {
                merp[i] = nn - 1 - merp[i];
            }
            return merp;
        }
        if (kcur >= low) {
            vector<int> numsList(nn);
            for (int i = 0; i < nn; i++) {
                numsList[i] = i;
            }
            return binaryFunc(numsList, kcur - low, half);
        }
        vector<long long> offset;
        offset.push_back(2);
        int lastIdx = -1;
        for (int idx = 0; idx < half - 1; idx++) {
            __int128 v = (__int128)offset.back() * 2;
            if (idx < 61) {
                v += (__int128)1 << idx;
            } else {
                v += INF;
            }
            long long vv = v > INF ? INF : (long long)v;
            offset.push_back(vv);
            lastIdx = idx;
            if (vv > 1000000000000000000LL) {
                break;
            }
        }
        {
            __int128 v = (__int128)offset.back();
            if (lastIdx + 1 < 61) {
                v += (__int128)1 << (lastIdx + 1);
            } else {
                v += INF;
            }
            long long vv = v > INF ? INF : (long long)v;
            offset.push_back(vv);
        }
        vector<int> bit(nn + 2, 0);
        for (int i = 1; i <= nn; i++) {
            bit[i] = i & -i;
        }
        int bitMask = 1;
        while (bitMask <= nn) {
            bitMask <<= 1;
        }
        bitMask >>= 1;
        auto bitAdd = [&](int idx, int delta) {
            for (; idx <= nn; idx += idx & -idx) {
                bit[idx] += delta;
            }
        };
        auto kth = [&](int order) {
            int idx = 0;
            for (int step = bitMask; step > 0; step >>= 1) {
                int nxt = idx + step;
                if (nxt <= nn && bit[nxt] <= order) {
                    order -= bit[nxt];
                    idx = nxt;
                }
            }
            return idx;
        };
        vector<char> removed(nn, 0);
        vector<int> perm;
        perm.reserve(nn);
        int curN = nn;
        int curHalf = half;
        long long curK = kcur;
        while (true) {
            if (curK < 2) {
                int add = curHalf + (int)curK;
                for (int i = 0; i < curN; i++) {
                    int idxx = (int)(((long long)i * add) % curN);
                    int val = kth(idxx);
                    perm.push_back(val);
                }
                break;
            }
            int i = (int)(upper_bound(offset.begin(), offset.end(), curK) - offset.begin());
            long long offsetPrev = (i == 0 ? 0 : offset[i - 1]);
            curK -= offsetPrev;
            if (curK >= offsetPrev) {
                vector<int> numsList;
                numsList.reserve(curN);
                for (int v = 0; v < nn; v++) {
                    if (!removed[v]) {
                        numsList.push_back(v);
                    }
                }
                vector<int> binRes = binaryFunc(numsList, curK - offsetPrev, i);
                for (size_t t = 0; t < binRes.size(); t++) {
                    perm.push_back(binRes[t]);
                }
                break;
            }
            int val1 = kth(i);
            bitAdd(val1 + 1, -1);
            removed[val1] = 1;
            int val2 = kth(i + curHalf - 1);
            bitAdd(val2 + 1, -1);
            removed[val2] = 1;
            perm.push_back(val1);
            perm.push_back(val2);
            curN -= 2;
            curHalf -= 1;
        }
        return perm;
    };
    vector<int> res0 = smart(n, kk);
    if (res0.empty()) {
        return vector<int>(1, -1);
    }
    for (int i = 0; i < n; i++) {
        res0[i] += 1;
    }
    return res0;

}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int n = stoi(first_multiple_input[0]);

        long k = stol(first_multiple_input[1]);

        vector<int> result = solve(n, k);

        for (size_t i = 0; i < result.size(); i++) {
            fout << result[i];

            if (i != result.size() - 1) {
                fout << " ";
            }
        }

        fout << "\n";
    }

    fout.close();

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
