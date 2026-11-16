class Solution {
public:
    vector<int> resultArray(vector<int>& nums) {
        int size = nums.size();
        vector<int> sortedValues = nums;
        sort(sortedValues.begin(), sortedValues.end());
        sortedValues.erase(unique(sortedValues.begin(), sortedValues.end()),
                           sortedValues.end());
        FenwickTree firstTree(sortedValues.size());
        FenwickTree secondTree(sortedValues.size());
        vector<int> firstArray;
        vector<int> secondArray;
        firstArray.push_back(nums[0]);
        firstTree.add(rankOf(sortedValues, nums[0]), 1);
        secondArray.push_back(nums[1]);
        secondTree.add(rankOf(sortedValues, nums[1]), 1);
        for (int i = 2; i < size; i++) {
            int rank = rankOf(sortedValues, nums[i]);
            int firstGreater =
                (int)firstArray.size() - firstTree.prefixSum(rank);
            int secondGreater =
                (int)secondArray.size() - secondTree.prefixSum(rank);
            if (firstGreater > secondGreater ||
                (firstGreater == secondGreater &&
                 firstArray.size() <= secondArray.size())) {
                firstArray.push_back(nums[i]);
                firstTree.add(rank, 1);
            } else {
                secondArray.push_back(nums[i]);
                secondTree.add(rank, 1);
            }
        }
        firstArray.insert(firstArray.end(), secondArray.begin(),
                          secondArray.end());
        return firstArray;
    }

private:
    struct FenwickTree {
        vector<int> tree;
        FenwickTree() {}
        FenwickTree(int size) : tree(size + 1, 0) {}
        void add(int index, int delta) {
            for (; index < (int)tree.size(); index += index & -index) {
                tree[index] += delta;
            }
        }
        int prefixSum(int index) const {
            int sum = 0;
            for (; index > 0; index -= index & -index) {
                sum += tree[index];
            }
            return sum;
        }
    };
    int rankOf(const vector<int>& sortedValues, int value) {
        return lower_bound(sortedValues.begin(), sortedValues.end(), value) -
               sortedValues.begin() + 1;
    }
};
