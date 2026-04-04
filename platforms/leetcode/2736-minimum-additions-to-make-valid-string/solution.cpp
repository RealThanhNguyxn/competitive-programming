class Solution {
public:
    int addMinimum(string word) {
        char want = 'a';
        int r = 0;
        for (int i = 0; i < word.length() || want != 'a'; ) {
            if (i < word.length() && word[i] == want) {
                ++i;
            } else {
                ++r;
            }
            if (++want == 'd') {
                want = 'a';
            }
        }
        return r;
        
    }
};
