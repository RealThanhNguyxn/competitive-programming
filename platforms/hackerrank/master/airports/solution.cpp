#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'airports' function below.
 *
   * The function is expected to return an INTEGER_ARRAY.
   * The function accepts following parameters:
   *  1. INTEGER d
   *  2. INTEGER_ARRAY x
   */
  
  vector<int> airports(int d, vector<int> x) {
    int n = (int)x.size();
    vector<int> ans;
    ans.reserve(n);
    long long dd = d;
    const long long INFLL = (long long)4e18;
    long long min1 = INFLL;
    long long min2 = INFLL;
    long long max1 = -INFLL;
    long long max2 = -INFLL;
    set<long long> zset;
    multiset<long long> gaps;
    long long Lthr = 0;
    long long Rthr = 0;
    bool done = false;
    auto gapEraseOne = [&](long long g) {
        auto it = gaps.find(g);
        if (it != gaps.end()) {
            gaps.erase(it);
        }
    };
    function<void(long long)> insertZ = [&](long long val) {
        if (zset.find(val) != zset.end()) {
            return;
        }
        auto it = zset.lower_bound(val);
        long long succVal = (it == zset.end() ? Rthr : *it);
        long long predVal;
        if (it == zset.begin()) {
            predVal = Lthr;
        } else {
            auto it2 = it;
            --it2;
            predVal = *it2;
        }
        gapEraseOne(succVal - predVal);
        gaps.insert(val - predVal);
        gaps.insert(succVal - val);
        zset.insert(val);
    };
    function<void(long long)> removeZ = [&](long long val) {
        auto it = zset.find(val);
        if (it == zset.end()) {
            return;
        }
        auto itSucc = next(it);
        long long succVal = (itSucc == zset.end() ? Rthr : *itSucc);
        long long predVal;
        if (it == zset.begin()) {
            predVal = Lthr;
        } else {
            auto it2 = it;
            --it2;
            predVal = *it2;
        }
        gapEraseOne(val - predVal);
        gapEraseOne(succVal - val);
        gaps.insert(succVal - predVal);
        zset.erase(it);
    };
    for (int i = 0; i < n; i++) {
        long long val = x[i];
        if (val < min1) {
            min2 = min1;
            min1 = val;
        } else if (val < min2) {
            min2 = val;
        }
        if (val > max1) {
            max2 = max1;
            max1 = val;
        } else if (val > max2) {
            max2 = val;
        }
        if (done) {
            ans.push_back(0);
            continue;
        }
        if (i == 0) {
            Lthr = max1 - dd;
            Rthr = min1 + dd;
            gaps.insert(Rthr - Lthr);
            if (Lthr < val && val < Rthr) {
                insertZ(val);
            }
            ans.push_back(0);
            continue;
        }
        if (max1 - min1 >= 2 * dd) {
            ans.push_back(0);
            done = true;
            continue;
        }
        long long newL = max1 - dd;
        long long newR = min1 + dd;
        if (newL != Lthr) {
            while (!zset.empty() && *zset.begin() <= newL) {
                removeZ(*zset.begin());
            }
            long long firstVal = zset.empty() ? Rthr : *zset.begin();
            gapEraseOne(firstVal - Lthr);
            Lthr = newL;
            gaps.insert(firstVal - Lthr);
        }
        if (newR != Rthr) {
            while (!zset.empty() && *zset.rbegin() >= newR) {
                removeZ(*zset.rbegin());
            }
            long long lastVal = zset.empty() ? Lthr : *zset.rbegin();
            gapEraseOne(Rthr - lastVal);
            Rthr = newR;
            gaps.insert(Rthr - lastVal);
        }
        if (Lthr < val && val < Rthr) {
            insertZ(val);
        }
        long long spread = max1 - min1;
        long long Dspread = dd - spread;
        if (Dspread < 0) {
            Dspread = 0;
        }
        long long cost0 = Dspread;
        long long db1 = (min1 + dd) - min2;
        if (db1 < 0) {
            db1 = 0;
        }
        if (db1 > cost0) {
            cost0 = db1;
        }
        long long costLast = Dspread;
        long long daLast = max2 - (max1 - dd);
        if (daLast < 0) {
            daLast = 0;
        }
        if (daLast > costLast) {
            costLast = daLast;
        }
        long long Gmax = gaps.empty() ? 0 : *gaps.rbegin();
        long long interiorCost = (Rthr - Lthr) - Gmax;
        long long best = cost0;
        if (costLast < best) {
            best = costLast;
        }
        if (interiorCost < best) {
            best = interiorCost;
        }
        ans.push_back((int)best);
    }
    return ans;
  }

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);
        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int n = stoi(first_multiple_input[0]);

        int d = stoi(first_multiple_input[1]);

        string x_temp_temp;
        vector<int> x(n);

        for (int i = 0; i < n; i++) {
            int x_item;
            cin >> x_item;
            x[i] = x_item;
        }
        string dummy_line;
        getline(cin, dummy_line);        vector<int> result = airports(d, x);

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
