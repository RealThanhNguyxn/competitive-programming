class Solution {
public:
    int minimumChanges(string s, int k) {
        int n = static_cast<int>(s.size());
        const char* text = s.c_str();

        // cost[left][right]: minimum changes to make s[left..right]
        // a semi-palindrome. Static arrays avoid repeated allocation.
        static int cost[200][200];
        static int dp[101][201];

        for (int length = 2; length <= n; ++length) {
            for (int left = 0; left + length - 1 < n; ++left) {
                int right = left + length - 1;
                int best = length;

                for (int divisor = 1; divisor * 2 <= length; ++divisor) {
                    if (length % divisor != 0) {
                        continue;
                    }

                    int changes = 0;

                    for (int residue = 0; residue < divisor; ++residue) {
                        int low = left + residue;
                        int high = left + residue +
                                   ((length - 1 - residue) / divisor) * divisor;

                        while (low < high) {
                            if (text[low] != text[high]) {
                                ++changes;
                            }
                            low += divisor;
                            high -= divisor;
                        }

                        if (changes >= best) {
                            break;
                        }
                    }

                    best = min(best, changes);

                    if (best == 0) {
                        break;
                    }
                }

                cost[left][right] = best;
            }
        }

        // dp[parts][end]: minimum changes to split s[0..end)
        // into `parts` semi-palindromes.
        const int INF = 1000000000;

        for (int parts = 0; parts <= k; ++parts) {
            for (int end = 0; end <= n; ++end) {
                dp[parts][end] = INF;
            }
        }

        dp[0][0] = 0;

        for (int parts = 1; parts <= k; ++parts) {
            int firstEnd = 2 * parts;
            int lastEnd = n - 2 * (k - parts);

            for (int end = firstEnd; end <= lastEnd; ++end) {
                int best = INF;
                int firstStart = 2 * (parts - 1);
                int lastStart = end - 2;

                for (int start = firstStart; start <= lastStart; ++start) {
                    int previous = dp[parts - 1][start];

                    if (previous == INF) {
                        continue;
                    }

                    best = min(best, previous + cost[start][end - 1]);
                }

                dp[parts][end] = best;
            }
        }

        return dp[k][n];
    }
};

