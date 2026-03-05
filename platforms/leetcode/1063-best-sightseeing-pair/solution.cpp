class Solution {
public:
    int maxScoreSightseeingPair(vector<int>& A) {
        int res = 0, imax = 0;
        for(int i = 0; i < A.size(); ++i) {
            res = max(res, imax + A[i] - i);
            imax = max(imax, A[i] + i);
        }
        return res;
    }
};
