class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        int n = nums.size();
        return quickSelect(nums, 0, n - 1, n - k);
    }

private:
    int quickSelect(vector<int>& A, int l, int r, int target) {
        if (l == r) return A[l];
        int pivot = A[l + rand() % (r - l + 1)];
        int i = l, j = r, idx = l;
        while (idx <= j) {
            if (A[idx] < pivot) swap(A[i++], A[idx++]);
            else if (A[idx] > pivot) swap(A[idx], A[j--]);
            else idx++;
        }
        if (target < i) return quickSelect(A, l, i - 1, target);
        if (target > j) return quickSelect(A, j + 1, r, target);
        return pivot;
    }
};
