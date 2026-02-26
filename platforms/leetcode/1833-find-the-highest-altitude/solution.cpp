class Solution {
public:
    int largestAltitude(vector<int>& gain) {
        int currentAltitude = 0;
        int maxAltitude = 0;

        for (int value : gain) {
            currentAltitude += value;
            maxAltitude = max(maxAltitude, currentAltitude);
        }

        return maxAltitude;
    }
};
