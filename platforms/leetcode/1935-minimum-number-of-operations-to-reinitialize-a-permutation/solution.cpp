class Solution {
    public:
    int reinitializePermutation(int n) {
    int position = 1;
    int operations = 0;
    do {
    if (position < n / 2) {
    position *= 2;
    } else {
    position = 2 * (position - n / 2) + 1;
    }
    ++operations;
    } while (position != 1);
    return operations;
    }
    };
