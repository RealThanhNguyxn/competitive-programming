class Solution {
public:
    vector<int> z_function(string s) {
        int n = s.size();
        vector<int> z(n);
        int l = 0, r = 0;
        for(int i = 1; i < n; i++) {
            if(i < r) {
                z[i] = min(r - i, z[i - l]);
            }
            while(i + z[i] < n && s[z[i]] == s[i + z[i]]) {
                z[i]++;
            }
            if(i + z[i] > r) {
                l = i;
                r = i + z[i];
            }
        }
        return z;
    }
    int minimumTimeToInitialState(string word, int k) {
        vector<int> z = z_function(word);
        int n = word.length();
        for(int i=0;i<n;++i) {
            if (i%k == 0 && z[i] == n - i) {
                return i/k;
            }
        }
        return (n+k-1)/k;
    }
};
