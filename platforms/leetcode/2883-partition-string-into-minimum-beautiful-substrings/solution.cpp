class Solution {
public:
    bool isPow(int n) {
    while (n > 1) {
      if (n % 5 != 0) return false;
        n /= 5;
     }
     if(n == 1){
         return true;
     }
      else {
         return false;
      }
    }
    int minimumBeautifulSubstrings(string s) {
    int n=s.length();
    if (s.empty()) return 0;
    if (s[0] == '0') return -1;
    int minn= INT_MAX;
    for (int i = 1; i <= n; i++) {
        string pre = s.substr(0, i);
        if (isPow(stoi(pre, nullptr, 2))) {
            string suf= s.substr(i);
            int res=minimumBeautifulSubstrings(suf);
            if (res != -1) minn= min(minn, 1 + res);
        }
    }
    if(minn== INT_MAX){
        return -1;
    }else{
       return minn; 
     }
   }
};
