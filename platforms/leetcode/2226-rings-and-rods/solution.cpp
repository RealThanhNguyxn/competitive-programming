class Solution {
public:
    int countPoints(string rings) {
        unordered_map<int, unordered_set<char>> rods{};
        for(size_t i = 0; i < rings.size(); i+=2)
            rods[rings[i+1]].insert(rings[i]);
        int cnt = 0;
        for(pair<int, unordered_set<char>> pr : rods)
            if(pr.second.size() == 3)
                ++cnt;
        return cnt;
    }
};
