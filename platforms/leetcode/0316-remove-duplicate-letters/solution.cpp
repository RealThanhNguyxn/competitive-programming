#include <string>
using namespace std;

class Solution {
public:
    string removeDuplicateLetters(string s) {
        int cnt[26] = {0};
        bool in[26] = {false};

        for (char c : s) cnt[c - 'a']++;

        string st;
        st.reserve(26);

        for (char c : s) {
            int x = c - 'a';
            cnt[x]--;

            if (in[x]) continue;

            while (!st.empty()) {
                char top = st.back();
                int y = top - 'a';
                if (top > c && cnt[y] > 0) {
                    st.pop_back();
                    in[y] = false;
                } else break;
            }

            st.push_back(c);
            in[x] = true;
        }

        return st;
    }
};

