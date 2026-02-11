
class Solution {
public:
    string reverseWords(string s) {
        
        int left=0,right=0;
        while(right<=s.size())
        {
            char ch=s[right];
            if(ch == ' '|| right==s.size())
            {
                int rightmost = right+1;
                right--;
                while(left<right)
                {
                    swap(s[right--],s[left++]);
                }
                left=right=rightmost;
            }
            right++;
        }
        return s;
    }
};
