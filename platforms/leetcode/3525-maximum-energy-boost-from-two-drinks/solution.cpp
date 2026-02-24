class Solution {
public:
    long long maxEnergyBoost(vector<int>& energyDrinkA, vector<int>& energyDrinkB) {
        int n = energyDrinkA.size();
        long long maxBoost = 0;
        
        // Two variables to track the energy boost if we stick with A or B
        long long currentBoostA = 0, currentBoostB = 0;
        
        // Iterate through each hour
        for (int i = 0; i < n; ++i) {
            // Calculate the new boost values considering the switch
            long long newBoostA = max(currentBoostA + energyDrinkA[i], currentBoostB);
            long long newBoostB = max(currentBoostB + energyDrinkB[i], currentBoostA);
            
            // Update the current boosts
            currentBoostA = newBoostA;
            currentBoostB = newBoostB;
        }
        
        // The maximum boost will be the higher of the two at the last hour
        maxBoost = max(currentBoostA, currentBoostB);
        
        return maxBoost;
    }
};
