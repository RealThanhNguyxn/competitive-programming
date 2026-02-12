class Solution {
public:
    int n, sessionTime;
    pair<int, int> memo[1<<14] = {};
    int minSessions(vector<int>& tasks, int sessionTime) {
        n = tasks.size();
        this->sessionTime = sessionTime;
        memset(memo, -1, sizeof(memo));
        return dp(tasks, (1 << n) - 1).first;
    }
    pair<int, int> dp(vector<int>& tasks, int mask) {
        if (mask == 0) return {0, 0};
        if (memo[mask].first != -1) return memo[mask];
        int ans = n, ansRemainTime = 0;
        for (int i = 0; i < n; ++i) {
            if ((mask >> i) & 1) {
                int newMask = ~(1 << i) & mask; // clear i th bit
                auto [cntSession, remainTime] = dp(tasks, newMask);
                if (tasks[i] <= remainTime) { // Consume current session
                    remainTime = remainTime - tasks[i]; 
                } else { // Create new session
                    remainTime = sessionTime - tasks[i];
                    cntSession += 1; 
                }
                if (cntSession < ans || cntSession == ans && remainTime > ansRemainTime) {
                    ans = cntSession;
                    ansRemainTime = remainTime;
                }
            }
        }
        return memo[mask] = {ans, ansRemainTime};
    }
};
