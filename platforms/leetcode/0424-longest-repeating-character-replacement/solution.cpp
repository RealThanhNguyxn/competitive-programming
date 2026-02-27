class Solution {
public:
    int characterReplacement(string s, int k) {
        vector<int> freq(26, 0);
        int left = 0, maxFreq = 0, result = 0;

        for (int right = 0; right < s.size(); right++) {
            // Increase the count for this character
            freq[s[right] - 'A']++;
            // Track the most frequent char in window
            maxFreq = max(maxFreq, freq[s[right] - 'A']);

            // If replacements needed > k, shrink from left
            while ((right - left + 1) - maxFreq > k) {
                freq[s[left] - 'A']--;
                left++;
            }

            // Update longest valid window
            result = max(result, right - left + 1);
        }
        return result;
    }
};
