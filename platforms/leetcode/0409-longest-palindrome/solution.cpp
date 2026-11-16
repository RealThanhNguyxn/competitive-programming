class Solution {
    public:
    int longestPalindrome(string s) {
    unsigned long long oddMask = 0;
    for (char letter : s) {
    int index = letter >= 'a' ? letter - 'a' + 26 : letter - 'A';
    oddMask ^= 1ULL << index;
    }
    int oddCount = __builtin_popcountll(oddMask);
    int length = int(s.size()) - oddCount;
    if (oddCount > 0) {
    ++length;
    }
    return length;
    }
    };
