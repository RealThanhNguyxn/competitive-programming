class Solution {
public:
    int minimumPushes(string word) {
        int res = 0;          // Stores total number of pushes
        int count = 1;        // Current push count (1st level, 2nd level, etc.)
        int n = word.length(); // Total number of characters

        // Process full groups of 8 characters
        while(n >= 8){
            n -= 8;               // Remove 8 characters
            res += count * 8;     // Each of these 8 characters needs 'count' pushes
            count++;              // Move to next push level
        }

        // Process remaining characters (less than 8)
        res += count * n;

        return res;
    }
};
