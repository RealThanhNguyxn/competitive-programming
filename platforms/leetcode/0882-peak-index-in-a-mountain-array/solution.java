class Solution {
    public int peakIndexInMountainArray(int[] arr) {
        int left = 0, right = arr.length - 1;

        while(left <= right){

            int mid = left + (right - left) / 2;
            // System.out.println("mid="+mid);
            if(arr[mid] < arr[mid + 1]) left = mid + 1;
            else right = mid - 1;
        }

        return left;

    }
}
