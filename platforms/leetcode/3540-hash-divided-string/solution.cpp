class Solution {
public:
    string stringHash(string s, int k) {
        string ans = "";
        int i =0;
        while(i < s.length()){
            int temp = 0;
            for(int j = i; j < i+k; j++){
                temp += s[j]-'a';
            }
            temp %= 26;
            ans += temp + 'a';
            i+=k;
        }
        return ans;
    }
};
