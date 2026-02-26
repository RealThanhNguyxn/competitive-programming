class Solution {
public:
    bool hasMatch(string s, string p) {
        string s1 = "", s2 = "";
        int i = 0 , j = 0;
        bool flag1 = false, flag2 = false;
        for(i; i<p.size(); i++){
            if(p[i] == '*') break;
            else s1 += p[i];
        }

        for(++i; i<p.size(); i++)
        s2 += p[i];

        if(s1.size() == 0)
        flag1 = true;
        else{
            for(j; j<s.size(); j++){
                if(s1 == s.substr(j,s1.size())){
                    j += s1.size();
                    flag1 = true;
                    break;
                }
            }
        }

        if(s2.size() == 0)
        flag2 = true;
        else{
            for(j; j<s.size(); j++){
                if(s2 == s.substr(j,s2.size())){
                    flag2 = true;
                    break;
                }
            }
        }

        return flag1 && flag2;
    }
};
