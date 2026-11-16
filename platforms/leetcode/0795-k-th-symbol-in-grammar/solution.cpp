class Solution
{
public:
    int kthGrammar(int n, int k)
    {
        // The symbol flips once for every right move,
        // so it is the parity of the ones in (k - 1).
        int flips = __builtin_popcount(k - 1);

        return flips & 1;
    }
};
