/*
    Problem Statement:
    -----------------
    We are given an integer array nums.

    For any subarray, we define its "min-product" as:

            min(subarray) * sum(subarray)

    Our goal:
        Find the maximum min-product among all possible subarrays.

    Since the result may be very large,
    we return the answer modulo 1_000_000_007.


    Brute Force Approach:
    --------------------
    Consider every possible subarray.

    For each subarray:
        1. Compute the minimum element.
        2. Compute the sum of the subarray.
        3. Calculate min * sum.

    Total number of subarrays:
            n(n+1)/2

    For each subarray computing minimum may take O(n).

    Total complexity:
            O(n^3)

    With optimizations using prefix sums we could reduce sum computation,
    but minimum still requires scanning.

    Even O(n^2) is too slow for n up to 1e5.

    Therefore brute force is infeasible.


    Key Observation:
    ----------------
    Instead of enumerating all subarrays,
    we can reverse the thinking.

    Suppose nums[i] is the minimum element of a subarray.

    Then the subarray must extend left and right
    until we encounter a number strictly smaller than nums[i].

    This means:
        nums[i] remains the minimum within that range.


    So for each element nums[i],
    we want to find:

        left boundary  → first smaller element to the left
        right boundary → first smaller element to the right

    This gives the maximum subarray where nums[i] is the minimum.


    Example:
    --------
    nums = [3,1,5,6,4,2]

    If nums[i] = 4

    Largest region where 4 remains minimum might be:

            [5,6,4]

    Within this region,
    any extension would introduce a smaller number.


    Prefix Sum Optimization:
    -----------------------
    To quickly compute subarray sums we use prefix sums.

    preSum[i] = sum of first i elements

    Then:

            sum(l..r) = preSum[r+1] - preSum[l]


    Monotonic Stack Insight:
    -----------------------
    We need to efficiently find previous smaller elements.

    This can be done using a monotonic increasing stack.

    The stack maintains indices of elements in increasing order.

    When we encounter a smaller element,
    it means the current element becomes
    the "next smaller element" for stack top.


    Algorithm:
    ----------
    1. Compute prefix sums.

    2. Traverse array with a monotonic stack.

    3. When we find an element smaller than stack top,
        pop stack.

        The popped element becomes the minimum
        of the subarray bounded by:

                left boundary
                current index


    4. Compute min-product using:

            min * subarray_sum


    5. Track the maximum.


    Why This Works:
    ---------------
    Every element is treated exactly once
    as the minimum of its largest valid region.

    Thus we avoid recomputing overlapping subarrays.


    Complexity Analysis:
    --------------------

    Time Complexity:
        Each index pushed once and popped once.

        Stack operations = O(n)

        Prefix sum computation = O(n)

        Total time = O(n)


    Space Complexity:
        Prefix array + stack

        O(n)


    Final Result:
        Return maximum min-product modulo 1e9+7.
*/

class Solution {
    public int maxSumMinProduct(int[] nums) {

        int mod = 1_000_000_007 ;

        int n = nums.length ;

        long[] preSum = new long[n + 1] ;
        for(int i = 0 ; i < n ; i ++)
        {
            preSum[i + 1] = preSum[i] + nums[i] ;
        }

        int[] stack = new int[n + 1] ;
        int top = -1 ;

        long res = 0 ;

        for(int i = 0 ; i <= n ; i ++)
        {
            while(top >= 0 && (i == n || nums[stack[top]] > nums[i]))
            {
                int min = nums[stack[top --]] ;

                int prevIdx = top < 0 ? 0 : stack[top] + 1 ;

                res = Math.max(res, 1L * min * (preSum[i] - preSum[prevIdx])) ;
            }

            stack[++ top] = i ;

        }

        return (int)(res % mod) ;

        // int[] prevMin = new int[n] ;
        // for(int i = 0 ; i < n ; i ++)
        // {
        //     while(top >= 0 && nums[stack[top]] >= nums[i]) top -- ;

        //     prevMin[i] = top == -1 ? -1 : stack[top] ;

        //     stack[++ top] = i ;
        // }

        // stack = new int[n + 1] ;
        // top = -1 ;

        // int[] nextMin = new int[n] ;
        // for(int i = n - 1 ; i >= 0 ; i --)
        // {
        //     while(top >= 0 && nums[stack[top]] >= nums[i]) top -- ;

        //     nextMin[i] = top == -1 ? n : stack[top] ;

        //     stack[++ top] = i ;
        // }

        // long res = 0 ;

        // for(int i = 0 ; i < n ; i ++)
        // {
        //     int val = nums[i] ;
        //     int prevIdx = prevMin[i] ;
        //     int nextIdx = nextMin[i] ;

        //     long score = 1L * val * (preSum[nextIdx] - preSum[prevIdx + 1]) ;

        //     res = Math.max(res, score) ;
        // }

    }
}
