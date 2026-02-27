class Solution {
public:
    int maxSatisfied(vector<int>& customers, vector<int>& grumpy, int minutes) {
        int baseSatisfied = 0;
        int windowGain = 0;
        int maxGain = 0;

        for (int i = 0; i < customers.size(); ++i) {
            // Always satisfied customers when not grumpy
            if (grumpy[i] == 0) {
                baseSatisfied += customers[i];
            }

            // If grumpy, add to windowGain
            if (grumpy[i] == 1) {
                windowGain += customers[i];
            }

            // Slide window
            if (i >= minutes && grumpy[i - minutes] == 1) {
                windowGain -= customers[i - minutes];
            }

            maxGain = max(maxGain, windowGain);
        }

        return baseSatisfied + maxGain;
    }
};
