class Solution {
public:
    int findLucky(vector<int>& arr) {
        // read constraints first
        vector<int> freq(501);
        for (int i = 0; i < arr.size(); i++)
            freq[arr[i]]++;
        for (int i = 500; i > 0;i--)  // 1<=arr[i]<=500; so 0 will never be an element of the array. So noneed to check till 0
         {         
            if (freq[i] == i)
                return i; // from last first index where freq[arr[i]]==arr[i] occurs is our greatest num which satisfies this condition.So that is  our lucky integer.
         }
        return -1;
    }
};
