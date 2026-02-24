class Solution {
public:
int helper(string a, string b) {
    int i = 0 , j = 0;
    int len = 0;
    while(i < a.size() && j < b.size()) {
        if(a[i] == b[j]) len++;
        else break;
        i++;
        j++;
    }
    return len;
}
    vector<int> longestCommonPrefix(vector<string>& words) {
        int n = words.size();
        if(n == 1) return {0};
        vector<int>pre(n, 0);
        for(int i = 1 ; i < n ; i++) {
            int l = helper(words[i], words[i - 1]) ;
            pre[i] = max(l, pre[i - 1]);
        }
        vector<int>suff(n, 0);
        for(int i = n - 2 ; i >= 0 ; i--) {
            int l = helper(words[i], words[i + 1]) ;
            suff[i] = max(l, suff[i + 1]);
        }
        vector<int>ans(n);
        for(int i = 0 ; i < n ; i++) {
            if(i == 0) {
                ans[i] = suff[i + 1];
            }
            else if(i == n - 1) ans[i] = pre[i - 1];
            else {
                int l = pre[i - 1];
                int r = suff[i + 1];
                int mx = helper(words[i+1], words[i-1]);
                ans[i] = max(max(l, r), mx);
            }
        }
        return ans;
    }
};
