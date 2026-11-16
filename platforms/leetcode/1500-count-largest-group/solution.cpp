class Solution {
public:
    int countLargestGroup(int n) {
        int groupSizes[37] = {};
        int largestGroupSize = 0;

        for (int number = 1; number <= n; ++number) {
            int digitSum = 0;
            int remaining = number;

            while (remaining > 0) {
                digitSum += remaining % 10;
                remaining /= 10;
            }

            ++groupSizes[digitSum];

            if (groupSizes[digitSum] > largestGroupSize) {
                largestGroupSize = groupSizes[digitSum];
            }
        }

        int largestGroupCount = 0;

        for (int groupSize : groupSizes) {
            if (groupSize == largestGroupSize) {
                ++largestGroupCount;
            }
        }

        return largestGroupCount;
    }
};
