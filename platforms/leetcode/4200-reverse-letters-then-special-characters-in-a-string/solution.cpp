class Solution {
public:
    string reverseByType(string s) {
        
        string l="";
        string sp ="";

        for(int i=s.size()-1;i>=0;i--){

              if(s[i]>=97 && s[i] <=122) l += s[i];
              else sp += s[i];
        }

        int k=0,j=0;

        string ans="";

         for(int i=0;i<s.size();i++){

              if(s[i]>=97 && s[i] <=122) {
                ans += l[k];
                k++;
              }
              else{
                 ans += sp[j];
                 j++;
              }
              
        }

        return ans;
    }
};
