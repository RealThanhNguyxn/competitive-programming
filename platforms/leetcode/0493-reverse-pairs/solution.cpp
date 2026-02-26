class Solution {
public:
    int reversePairs(vector<int>& nums) {
        return mergeSort(nums, 0, nums.size() - 1);
    }

private:
    int mergeSort(vector<int>& a, int l, int r) {
        if (l >= r) return 0;
        int mid = (l + r) / 2;
        int cnt = mergeSort(a, l, mid) + mergeSort(a, mid + 1, r);

        int j = mid + 1;
        for (int i = l; i <= mid; ++i) {
            while (j <= r && (long long)a[i] > 2LL * a[j]) {
                j++;
            }
            cnt += (j - (mid + 1));
        }

        vector<int> temp;
        int i = l, k = mid + 1;
        while (i <= mid && k <= r) {
            if (a[i] <= a[k])
                temp.push_back(a[i++]);
            else
                temp.push_back(a[k++]);
        }
        while (i <= mid) temp.push_back(a[i++]);
        while (k <= r) temp.push_back(a[k++]);

        for (int p = l; p <= r; ++p) {
            a[p] = temp[p - l];
        }
        return cnt;
    }
};
