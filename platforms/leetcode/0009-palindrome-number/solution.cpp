class Solution {
public:
    bool isPalindrome(int x) {
        long long reversed = 0;
        int origin = x;
        if (x < 0) return false;
        while(origin !=0){
            int lastDigit = origin % 10;
            reversed = reversed * 10 + lastDigit;
            origin /= 10;
        }
            if(reversed == x){
                return true;
            }
            else{
                return false;
            }
    }
};
