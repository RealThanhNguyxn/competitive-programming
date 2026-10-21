class Solution {
public:
    int minOperations(string s) {
        int n = s.length();
        bool is_sorted = true;
        char min_c = 'z' + 1, max_c = 'a' - 1;
        int min_count = 0, max_count = 0;

        for (int i = 0; i < n; ++i) {
            if (i > 0 && s[i - 1] > s[i]) {
                is_sorted = false;
            }
            if (s[i] < min_c) {
                min_c = s[i];
                min_count = 1;
            } else if (s[i] == min_c) {
                min_count++;
            }
            if (s[i] > max_c) {
                max_c = s[i];
                max_count = 1;
            } else if (s[i] == max_c) {
                max_count++;
            }
        }

        if (is_sorted) return 0;
        if (n == 2) return -1;
        if (s[0] == min_c || s[n - 1] == max_c) return 1;
        if (s[0] == max_c && max_count == 1 && s[n - 1] == min_c && min_count == 1) return 3;

        return 2;
    }
};
