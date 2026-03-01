class Solution {
public:
    int minPartitions(const std::string& n) {
        char mx = '0';
        for (char c : n) {
            if (c > mx) {
                mx = c;
                if (mx == '9') return 9; // early exit: cannot get larger
            }
        }
        return mx - '0';
    }
};
