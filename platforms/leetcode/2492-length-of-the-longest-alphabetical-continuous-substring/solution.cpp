class Solution {
public:
    int longestContinuousSubstring(string s) {
        
        int n=s.size();
        if(n==1) return n;

        int maxLen=1;
        int i=1;
        int j=1;

        while(i<n && j<n){
            if(s[j]-s[j-1]!=1){
                i++;
                j++;
            }
            else{
                while(s[j]-s[j-1]==1){
                    j++;
                }
                int len=j-i+1;
                i=j;
                maxLen=max(len,maxLen);
            }
        }

        return maxLen;

    }
};
