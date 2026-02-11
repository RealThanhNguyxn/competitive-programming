class Solution {
public:
    int minimizedStringLength(string& s) {

        bitset<26> seen; // bitset used to save memory

        for(const int& i : s){
            seen[i-97] = true;
        }

        int ans{}; // short from of ans = 0;

        for(int i = 0; i < 26; ++i)
            if(seen[i])
                ++ans;

        return ans;
    }
};
