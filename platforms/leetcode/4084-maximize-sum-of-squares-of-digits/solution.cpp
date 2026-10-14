class Solution {
public:
    string maxSumOfSquares(int num, int sum) {
        if (sum > 9LL * num) return "";
        
        int q = sum / 9;
        int r = sum % 9;
        
        string res(num, '0');
        fill_n(res.begin(), q, '9');
        if (r > 0) {
            res[q] = '0' + r;
        }
        return res;
    }
};
