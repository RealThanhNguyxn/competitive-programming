class Solution {
public:
    bool canAliceWin(int n) {
        int stonesToRemove = 10;
        int movesPlayed = 0;

        while (n >= stonesToRemove) {
            n -= stonesToRemove;
            --stonesToRemove;
            ++movesPlayed;
        }

        return movesPlayed % 2 == 1;
    }
};
