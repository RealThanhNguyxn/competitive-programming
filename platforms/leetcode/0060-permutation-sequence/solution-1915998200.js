/**
 * @param {number} n
 * @param {number} k
 * @return {string}
 */
var getPermutation = function (n, k) {
    const fact = [1, 1, 2, 6, 24, 120, 720, 5040, 40320, 362880];
    const nums = [];
    for (let i = 1; i <= n; i++) nums.push(i);

    k--;
    let out = "";

    for (let pos = n; pos >= 1; pos--) {
        const idx = Math.floor(k / fact[pos - 1]);
        out += nums[idx];
        nums.splice(idx, 1);
        k %= fact[pos - 1];
    }

    return out;
};
