
function getSecondLargest(nums) {
    const unique = [...new Set(nums)].sort((a, b) => b - a);
    return unique[1];
}
