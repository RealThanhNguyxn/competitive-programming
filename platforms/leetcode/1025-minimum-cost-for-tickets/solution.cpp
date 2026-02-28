class Solution {
public:
    int mincostTickets(vector<int>& days, vector<int>& costs) {
        int n = days.size();
        vector<int> dp(366, INT_MAX);
        int minDay = days[0], maxDay = days[n - 1];
        dp[maxDay] = min(costs[0], min(costs[1], costs[2]));

        for(int i = n-2;i>=0;i--)
        {
            int day = days[i];
            // case: 1. 1 day pass
            auto itr = lower_bound(days.begin(), days.end(), day + 1);
            if(itr != days.end())
            {
                dp[day] = min(dp[day], costs[0] + dp[*itr]);
            }
            else
            {
                dp[day] = min(dp[day], costs[0]);
            }

            // case: 2. 7 day pass
            itr = lower_bound(days.begin(), days.end(), day + 7);
            if(itr != days.end())
            {
                dp[day] = min(dp[day], costs[1] + dp[*itr]);
            }
            else
            {
                dp[day] = min(dp[day], costs[1]);
            }

            // case: 3. 30 day pass
            itr = lower_bound(days.begin(), days.end(), day + 30);
            if(itr != days.end())
            {
                dp[day] = min(dp[day], costs[2] + dp[*itr]);
            }
            else
            {
                dp[day] = min(dp[day], costs[2]);
            }

        }

        return dp[minDay];
    }
};
