class Solution {
public:
    void countSumAndPutInBox(vector<int>& freq, int digit) {
        int sum = 0;
        while (digit != 0) {
            int rem = digit % 10;
            sum += rem;
            digit /= 10;
        }
        freq[sum]++;
    }
    int countBalls(int lowLimit, int highLimit) {
        // Max number = 100000
        // Max Sum wala number = 99999 => sum = 45
        //  So vector  is from 1 to 45;
        vector<int> freq(46, 0);
        for (int i = lowLimit; i <= highLimit; i++) {
            countSumAndPutInBox(freq, i);
        }
        int maxVal = INT_MIN;
        for (int i = 1; i <= 45; i++) {
            if (maxVal < freq[i]) {
                maxVal = freq[i];
            }
        }
        return maxVal;
    }
};
