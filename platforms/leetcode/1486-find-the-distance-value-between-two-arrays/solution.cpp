class Solution {
public:
    int findTheDistanceValue(vector<int>& arr1, vector<int>& arr2, int d) {
        int cnt = 0;
        for ( auto& x : arr1 ){
            bool check = true;
            for ( auto& y : arr2){
                check &= (abs(x-y) > d);
            }
            cnt += check;
        }
        return cnt;
    }
};
