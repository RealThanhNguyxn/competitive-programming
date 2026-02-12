class Solution {
public:
    int shortestSequence(vector<int>& rolls, int k) {
        int n=rolls.size();
        unordered_set<int>st;
        //jitni baar wo numbers from 1 to k aayenge array me utne length ka subsequence possible hoga
        int res=1;
        for(int i=0;i<n;i++){
            st.insert(rolls[i]);
            if(st.size()==k) {
                res++;
                st.clear();
            }
        }
        return res;
    }
};
