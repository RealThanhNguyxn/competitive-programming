class Solution {
public:
    bool hasSpecialSubstring(string s, int k) {
        if (s.size() < k) return false; // 🚫 If string is smaller than k, no valid substring exists

        for (int i = 0; i <= s.size() - k; i++) { // 🔍 Iterate through all possible substrings of length k
            int count = 1; // 🧮 Count consecutive identical characters

            // ✅ Check if all k characters in the substring are the same
            for (int j = i; j < i + k - 1; j++) {
                if (s[j] == s[j + 1]) {
                    count++; // ➕ Increase count if consecutive characters are the same
                } else {
                    break; // ❌ Break if mismatch occurs
                }
            }

            // 🔎 Ensure the substring is not part of a larger group
            if (count == k && (i == 0 || s[i - 1] != s[i]) && (i + k == s.size() || s[i + k] != s[i])) {
                return true; // 🎯 Found a valid special substring
            }
        }

        return false; // ❌ No valid substring found
    }
};
