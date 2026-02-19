class Solution {
    public int minChanges(int[] nums, int k) {
        int n = nums.length, count = n / 2, ans = n;
        int[] diff = new int[k + 2];
        for(int i = 0; i < n / 2; i++) {
            int a = Math.min(nums[i], nums[n - 1 - i]), b = Math.max(nums[i], nums[n - 1 - i]);
            diff[Math.max(k - a, b) + 1]++;
            diff[b - a]--;
            diff[b - a + 1]++;
        }
        for(int i = 0; i <= k; i++) {
            count += diff[i];
            ans = Math.min(ans, count);
        }
        return ans;
    }
}
