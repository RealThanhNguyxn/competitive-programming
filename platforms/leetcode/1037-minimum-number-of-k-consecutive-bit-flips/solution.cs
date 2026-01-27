public class Solution {
    public int MinKBitFlips(int[] nums, int k) {
        int n = nums.Length;
        int flips = 0; // Total number of flips
        int currentFlips = 0; // Number of flips affecting the current index
        int[] diff = new int[n + 1]; // Difference array to track flip operations

        for (int i = 0; i < n; i++) {
            // Update current flips based on the difference array
            currentFlips += diff[i];
            
            // Determine if the current bit is flipped an odd number of times or not
            if ((nums[i] + currentFlips) % 2 == 0) {
                // If it's 0 and should be 1, flip starting at index i
                if (i + k > n) {
                    return -1; // Not possible to flip a subarray of length k
                }
                flips++;
                currentFlips++;
                // Apply the flip operation
                diff[i + k]--;
            }
        }
        return flips;
    }
}
