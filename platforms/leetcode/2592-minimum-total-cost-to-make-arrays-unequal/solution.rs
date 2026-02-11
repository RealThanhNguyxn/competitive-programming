impl Solution {
    pub fn minimum_total_cost(a: Vec<i32>, b: Vec<i32>) -> i64 {
        let n = a.len();
        let mut f = vec![0; n + 1]; // Frequency of values in a and b

        // Step 1: Count the frequencies of numbers in a and b
        for i in 0..n {
            f[a[i] as usize] += 1;
            f[b[i] as usize] += 1;
        }

        // Step 2: If any number appears more than n times, return -1
        if f.iter().any(|&occ| occ >= n + 1) {
            return -1;
        }

        // Step 3: Initialize arrays for tracking swaps
        let mut todo = vec![false; n];
        let mut todo_cal = vec![0; n + 1]; // To track conflicts based on values
        let mut conflict = 0;
        let mut res = 0_i64; // Change to i64 to handle large numbers
        let mut idx = -1;

        // Step 4: Calculate conflicts where a[i] == b[i]
        for i in 0..n {
            if a[i] == b[i] {
                todo[i] = true;
                todo_cal[a[i] as usize] += 1;
                conflict += 1;
                res += i as i64;  // Adding the cost of the swap
            }
        }

        // Step 5: Find an index where the value appears more than half of the conflicts
        for i in 1..=n {
            if todo_cal[i] * 2 > conflict {
                idx = i as i32;
                break;
            }
        }

        // Step 6: If no such index, return the current total cost
        if idx == -1 {
            return res;
        }

        // Step 7: Try to resolve the conflicts by swapping
        for i in 0..n {
            if !todo[i] {
                if todo_cal[idx as usize] * 2 > conflict {
                    if a[i] != idx && b[i] != idx {
                        conflict += 1;
                        res += i as i64;
                    }
                }
            }
        }

        // Ensure that the result does not exceed i64 limit
        let max_limit = 4999950000_i64;
        if res > max_limit {
            return max_limit;  // Return the maximum possible value
        }

        res
    }
}
