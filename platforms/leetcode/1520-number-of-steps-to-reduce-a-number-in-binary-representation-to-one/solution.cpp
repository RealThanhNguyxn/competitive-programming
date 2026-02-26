class Solution {
public:
    int numSteps(string s) {
        int steps = 0, carry = 0;
        int i = (int)s.size() - 1;
        for (; i; --i) {
            int bit = s[i] & 1;
            steps += 1 + (bit ^ carry);
            carry |= bit;
        }
        return steps + carry;
    }
};
