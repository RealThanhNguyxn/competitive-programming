class Solution {
public:
    static bool isBalanced(string& num) {
        return accumulate(num.begin(), num.end(), 0, [&, i=1](int sum, char x) mutable{
            return sum+=(i*=(-1))*(x-'0');
        })==0;
    }
};
