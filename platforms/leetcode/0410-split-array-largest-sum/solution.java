class Solution {
    public int cntLargestSum(int[] arr, int k, int maxSum) {
        int cnt = 1;
        int curSum = 0;

        for (int num : arr) {
            if (num + curSum > maxSum) {
                cnt++;
                curSum = num;
            } else
                curSum += num;
        }

        return cnt;
    }

    public int splitArray(int[] arr, int k) {
        int low = Arrays.stream(arr).max().getAsInt();
        int high = Arrays.stream(arr).sum();

        while(low <= high){
            int mid = low +(high - low )/2;
            int cnt = cntLargestSum(arr, k, mid);

            if (cnt <= k)high = mid - 1;
            else low = mid + 1;
        }

        return low;
    }
}
