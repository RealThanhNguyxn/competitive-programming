class Solution {
public:
    int countNumbersWithUniqueDigits(int n) {
        if (n == 0) {
            return 1;
        }
        int total = 10;
        int choices = 9;
        for (int length = 2; length <= n; length++) {
            choices *= (11 - length);
            total += choices;
        }
        return total;
    }
};
