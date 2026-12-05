class Solution {
public:
    string resultingString(string s) {
        int stackSize = 0;

        for (char currentCharacter : s) {
            if (stackSize > 0) {
                char topCharacter = s[stackSize - 1];
                int difference = currentCharacter - topCharacter;
                bool areConsecutive =
                    difference == 1 || difference == -1 ||
                    difference == 25 || difference == -25;

                if (areConsecutive) {
                    stackSize--;
                    continue;
                }
            }

            s[stackSize] = currentCharacter;
            stackSize++;
        }

        s.resize(stackSize);
        return s;
    }
};
