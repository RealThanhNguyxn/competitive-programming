class Solution {
public:
    bool isMatching(char s1, char s2) {
        if ((s1 == 'L' && s2 == 'R') || (s1 == 'R' && s2 == 'L'))
            return true;
        else
            return false;
    }
    int balancedStringSplit(string s) {
        int n = s.size();
        int count = 0;
        stack<char> st;
        for (int i = 0; i < n; i++) {
            if (st.empty())
                st.push(s[i]);
            else {
                if (isMatching(st.top(), s[i])) {
                    st.pop();
                    if (st.empty())
                        count++;
                } else
                    st.push(s[i]);
            }
        }
        return count;
    }
};
