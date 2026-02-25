/**
 * @param {number[]} nums
 * @param {number} k
 * @return {number}
 */
var minOperations = function(nums, k) {
    let needed = new Set();
    for (let i = 1; i <= k; i++) needed.add(i);

    let ops = 0;

    for (let i = nums.length - 1; i >= 0; i--) {
        ops++;
        needed.delete(nums[i]);
        if (needed.size === 0) return ops;
    }
};
