class Solution {
public:
    string getHappyString(int n, int k) {
        // 3 * 2^(n-1) is the maximum number of happy strings
        int totalStrings = 3 << (n - 1); 
        if (k > totalStrings) return "";
        
        k--; // 0-indexed for bitwise extraction
        
        // Pre-allocate the string to avoid dynamic resizing overhead
        string result(n, ' '); 
        
        // Determine the first character directly
        result[0] = 'a' + (k >> (n - 1));
        
        // Branchless lookup table:
        // options[0] maps to 'a' -> next choices are 'b' (bit 0) or 'c' (bit 1)
        // options[1] maps to 'b' -> next choices are 'a' (bit 0) or 'c' (bit 1)
        // options[2] maps to 'c' -> next choices are 'a' (bit 0) or 'b' (bit 1)
        const char options[3][2] = {{'b', 'c'}, {'a', 'c'}, {'a', 'b'}};
        
        // Determine the remaining n-1 characters
        for (int i = 1; i < n; i++) {
            // Extract the exact bit deciding the path (0 for left, 1 for right)
            int bit = (k >> (n - 1 - i)) & 1;
            
            // Map previous character to the table and grab the new character
            result[i] = options[result[i - 1] - 'a'][bit];
        }
        
        return result;
    }
};
