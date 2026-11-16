class Solution {
public:
    int minSensors(int n, int m, int k) {
        long long coverage = 2LL * k + 1;
        long long rowGroups = (n + coverage - 1) / coverage;
        long long columnGroups = (m + coverage - 1) / coverage;
        return (int)(rowGroups * columnGroups);
    }
};
