
function getSecondLargest(nums) {
    // Loại bỏ trùng và sắp xếp giảm dần
    const unique = [...new Set(nums)].sort((a, b) => b - a);
    return unique[1];
}
