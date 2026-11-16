class Solution {
public:
    int maxProduct(vector<int>& nums, int k, int limit) {
        const int offset = 1800;
        const int sumCount = 2 * offset + 1;
        const int overLimit = -1;
        vector<array<unordered_set<int>, 2>> products(sumCount);
        vector<vector<int>> active(2);
        int size = nums.size();
        for (int index = 0; index < size; index++) {
            int value = nums[index];
            int remaining = size - index - 1;
            vector<int> snapshotStates;
            vector<int> snapshotStarts;
            vector<int> snapshotProducts;
            for (int parity = 0; parity < 2; parity++) {
                for (int sumIndex : active[parity]) {
                    snapshotStates.push_back(sumIndex * 2 + parity);
                    snapshotStarts.push_back((int)snapshotProducts.size());
                    for (int product : products[sumIndex][parity]) {
                        snapshotProducts.push_back(product);
                    }
                }
            }
            snapshotStarts.push_back((int)snapshotProducts.size());
            for (int state = 0; state < (int)snapshotStates.size(); state++) {
                int sumIndex = snapshotStates[state] / 2;
                int parity = snapshotStates[state] % 2;
                int sum = sumIndex - offset;
                if (sum != k && abs(k - sum) > 12 * (remaining + 1)) {
                    continue;
                }
                int newSum = (parity == 0) ? sum + value : sum - value;
                if (newSum < -offset || newSum > offset) {
                    continue;
                }
                if (newSum != k && abs(k - newSum) > 12 * remaining) {
                    continue;
                }
                int newParity = 1 - parity;
                for (int j = snapshotStarts[state];
                     j < snapshotStarts[state + 1]; j++) {
                    int sourceProduct = snapshotProducts[j];
                    int newProduct;
                    if (sourceProduct == overLimit) {
                        newProduct = (value == 0) ? 0 : overLimit;
                    } else {
                        newProduct = sourceProduct * value;
                        if (newProduct > limit) {
                            newProduct = overLimit;
                        }
                    }
                    addProduct(products, active, newSum + offset, newParity,
                               newProduct);
                }
            }
            if (value <= limit) {
                addProduct(products, active, value + offset, 1, value);
            } else {
                addProduct(products, active, value + offset, 1, overLimit);
            }
        }
        int answer = -1;
        int targetIndex = k + offset;
        if (targetIndex >= 0 && targetIndex < sumCount) {
            for (int parity = 0; parity < 2; parity++) {
                for (int product : products[targetIndex][parity]) {
                    if (product != overLimit) {
                        answer = max(answer, product);
                    }
                }
            }
        }
        return answer;
    }

private:
    void addProduct(vector<array<unordered_set<int>, 2>>& products,
                    vector<vector<int>>& active, int sumIndex, int parity,
                    int product) {
        auto& productSet = products[sumIndex][parity];
        if (productSet.empty()) {
            active[parity].push_back(sumIndex);
        }
        productSet.insert(product);
    }
};
