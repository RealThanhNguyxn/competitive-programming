class Solution {
    public:
    bool hasGroupsSizeX(vector<int>& deck) {
    int counts[10000] = {};
    for (int card : deck) {
    counts[card]++;
    }
    int groupSize = 0;
    for (int count : counts) {
    int first = groupSize;
    int second = count;
    while (second != 0) {
    int remainder = first % second;
    first = second;
    second = remainder;
    }
    groupSize = first;
    if (groupSize == 1) {
    return false;
    }
    }
    return groupSize > 1;
    }
    };
