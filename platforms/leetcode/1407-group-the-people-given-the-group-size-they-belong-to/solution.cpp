class Solution {
public:
    vector<vector<int>> groupThePeople(vector<int>& groupSizes) {
        int n = groupSizes.size();
          
          vector<vector<int>> result;
        unordered_map<int,vector<int>> mp;
        // size -> {}

        for(int i = 0; i< n; i++){
            int L = groupSizes[i];
            mp[L].push_back(i); // i is pushed corresponding to size

            if(mp[L].size() == L){ // if valid size arr found
                 result.push_back(mp[L]);
                 mp[L] = {}; // clean up the array
            }
        }
        return result;
    }
};
