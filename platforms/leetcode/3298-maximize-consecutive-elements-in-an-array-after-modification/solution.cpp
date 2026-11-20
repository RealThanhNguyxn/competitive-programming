class Solution {
public:
    int maxSelectedElements(vector<int>& nums) {
        sort(nums.begin(), nums.end());

        int answer = 0;
        int index = 0;
        int size = nums.size();

        int lastValue = -3;
        int lastLengthEndingAtValue = 0;
        int lastLengthEndingAtNext = 0;

        while (index < size) {
            int value = nums[index];
            int count = 0;

            while (index < size && nums[index] == value) {
                index++;
                count++;
            }

            int previousLength = 0;
            int currentLength = 0;

            if (value == lastValue + 1) {
                previousLength = lastLengthEndingAtValue;
                currentLength = lastLengthEndingAtNext;
            } else if (value == lastValue + 2) {
                previousLength = lastLengthEndingAtNext;
            }

            int lengthEndingAtValue = currentLength;

            if (previousLength + 1 > lengthEndingAtValue) {
                lengthEndingAtValue = previousLength + 1;
            }

            int lengthEndingAtNext = currentLength + 1;

            if (count >= 2 && previousLength + 2 > lengthEndingAtNext) {
                lengthEndingAtNext = previousLength + 2;
            }

            if (lengthEndingAtValue > answer) {
                answer = lengthEndingAtValue;
            }

            if (lengthEndingAtNext > answer) {
                answer = lengthEndingAtNext;
            }

            lastValue = value;
            lastLengthEndingAtValue = lengthEndingAtValue;
            lastLengthEndingAtNext = lengthEndingAtNext;
        }

        return answer;
    }
};

