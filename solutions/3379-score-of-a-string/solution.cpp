class Solution {
public:
    int scoreOfString(string s) {

        int n = s.length();

        // Variable to store the total score
        int score = 0;

        // Traverse the string from the second character
        for (int i = 1; i < n; i++) {

            // Add the absolute difference between
            // adjacent characters' ASCII values
            score += abs(s[i - 1] - s[i]);
        }

        // Return the final score
        return score;
    }
};
