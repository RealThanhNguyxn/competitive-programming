function sellingWood(m: number, n: number, prices: number[][]): number {
    // Initialize the DP table
    const dp: number[][] = Array.from({ length: m + 1 }, () => Array(n + 1).fill(0));

    // Populate the DP table based on the prices
    for (const [hi, wi, pricei] of prices) {
        dp[hi][wi] = Math.max(dp[hi][wi], pricei);
    }

    // Update the DP table considering all possible cuts
    for (let h = 1; h <= m; h++) {
        for (let w = 1; w <= n; w++) {
            // Vertical cuts
            for (let i = 1; i <= h / 2; i++) {
                dp[h][w] = Math.max(dp[h][w], dp[i][w] + dp[h - i][w]);
            }
            // Horizontal cuts
            for (let j = 1; j <= w / 2; j++) {
                dp[h][w] = Math.max(dp[h][w], dp[h][j] + dp[h][w - j]);
            }
        }
    }

    return dp[m][n];
}

