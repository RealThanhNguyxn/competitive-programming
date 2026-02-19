class Solution {
public:
    vector<int> bestTower(vector<vector<int>>& towers, vector<int>& center, int radius) {
        sort(towers.begin(), towers.end());
        vector<int> ans = {-1, -1};

        int q = -1;
        
        for(int i = 0; i < towers.size(); i++) {
            int dist = abs(center[0] - towers[i][0]) + abs(center[1] - towers[i][1]);
            if(dist <= radius && towers[i][2] > q){
                ans = {towers[i][0], towers[i][1]};
                q = towers[i][2];
            }
        }
        
        return ans;
    }
};
