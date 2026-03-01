impl Solution {
    pub fn average_value(nums: Vec<i32>) -> i32 {
        nums.into_iter()
            .filter(|n| n & 1 == 0 && n % 3 == 0)
            .zip(1..)
            .reduce(|(s, _), (n, d)| (s + n, d))
            .map_or(0, |(s, d)| s / d)
    }
}
