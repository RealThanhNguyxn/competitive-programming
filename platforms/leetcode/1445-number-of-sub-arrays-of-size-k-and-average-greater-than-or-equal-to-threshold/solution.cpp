class Solution {
public:
    int numOfSubarrays(vector<int>& arr, int k, int threshold) {
        int targetSum = threshold * k;      // Convert average to sum
        int windowSum = 0, count = 0;

        // Sum of first k elements
        for (int i = 0; i < k; i++)
            windowSum += arr[i];

        // Check the first window
        if (windowSum >= targetSum)
            count++;

        // Slide the window over the rest of the array
        for (int i = k; i < arr.size(); i++) {
            windowSum += arr[i];           // Add new element
            windowSum -= arr[i - k];       // Remove oldest element
            if (windowSum >= targetSum)
                count++;
        }
        return count;
    }
};
