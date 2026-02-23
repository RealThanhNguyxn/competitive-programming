class Solution {
public:
    vector<int> circularPermutation(int n, int start) {
        int N= 1<<n; // 2^n possible solutions
        vector <int> ans;
        for(int i=0;i<N;i++)
        {
            ans.push_back(i^(i>>1)); // the gray codes
        }
        int k= find(ans.begin(),ans.end(),start)-ans.begin();  // finding the start element and rotating 
        reverse(ans.begin(),ans.begin()+k);
        reverse(ans.begin()+k,ans.end());
        reverse(ans.begin(),ans.end());
        return ans;
    }
};
