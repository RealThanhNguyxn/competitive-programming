class Solution {
public:
    int winningPlayerCount(int n, vector<vector<int>>& pick) {
        unordered_set<int> p{};
        for(vector<int> v : pick)
            p.insert(v[0]);
        unordered_map<int, int> freq{};
        int cnt = 0;
        for(int i : p)
        {
            for(vector<int> v : pick)
            {
                if(v[0] == i)
                    freq[v[1]]++;
            }
            for(pair<int, int> p : freq)
                if(p.second > i)
                {
                    ++cnt;
                    break;
                }

            freq.clear();
        }
        return cnt;
    }
};
