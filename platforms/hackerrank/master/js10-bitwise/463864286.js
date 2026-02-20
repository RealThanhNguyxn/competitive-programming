
function getMaxLessThanK(n, k) {
    if (((k - 1) | k) <= n) {
        return k - 1;
    } else {
        return k - 2;
    }
}
