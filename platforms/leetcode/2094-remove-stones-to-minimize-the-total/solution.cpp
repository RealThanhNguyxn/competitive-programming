class Solution {
public:
    int minStoneSum(vector<int>& piles, int k) {
        int count[10001] = {0}, sum = 0;
        for(int i = 0, n = piles.size(); i < n; ++i){
            ++count[piles[i]];
            sum += piles[i];
        }
        for (int i = 10000; i && k; --i) {
            while (count[i] && k) {
                int remove = i / 2;
                sum -= remove;
                ++count[i - remove];
                --count[i];
                --k;
            }
        }
        return sum;
    }
};
