#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> arrayRankTransform(vector<int>& arr) {
        vector<int> vals = arr;
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());

        unordered_map<int, int> rank;
        rank.reserve(vals.size() * 2);
        rank.max_load_factor(0.7f);

        for (int i = 0; i < (int)vals.size(); ++i) {
            rank[vals[i]] = i + 1;
        }

        vector<int> res;
        res.reserve(arr.size());
        for (int x : arr) res.push_back(rank[x]);
        return res;
    }
};

