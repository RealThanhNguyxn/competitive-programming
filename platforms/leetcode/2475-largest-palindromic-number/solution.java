class Solution {
    public String largestPalindromic(String num) {

        int[] freq = new int[10];

        // Count frequency
        for (char c : num.toCharArray()) {
            freq[c - '0']++;
        }

        StringBuilder left = new StringBuilder();

        // Build left half
        for (int i = 9; i >= 0; i--) {

            // Avoid leading zero
            if (i == 0 && left.length() == 0)
                break;

            while (freq[i] >= 2) {
                left.append(i);
                freq[i] -= 2;
            }
        }

        // Choose middle digit
        StringBuilder middle = new StringBuilder();
        for (int i = 9; i >= 0; i--) {
            if (freq[i] > 0) {
                middle.append(i);
                break;
            }
        }

        // Edge case: only zeros
        if (left.length() == 0 && middle.length() == 0)
            return "0";

        String right = new StringBuilder(left).reverse().toString();

        return left.toString() + middle + right;
    }
}
