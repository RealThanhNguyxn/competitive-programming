class Solution {
public:
int minCostSetTime(int startAt, int moveCost, int pushCost, int targetSeconds) {
    int maxmins = targetSeconds / 60, ans = INT_MAX;
    for (int mins = 0; mins <= maxmins; mins++) {
        int secs = targetSeconds - mins * 60;
        if (secs > 99 || mins > 99) continue;
        ans = min(ans, cost(mins, secs, startAt, moveCost, pushCost));
    }
    return ans;
}
int cost(int mins, int secs, int startAt, int moveCost, int pushCost) {
    string s = to_string(mins * 100 + secs); char curr = (char)(startAt + '0');
    int res = 0;
    for(char ch: s) {
        if (ch == curr) res += pushCost;
        else {
            res += pushCost + moveCost;
            curr = ch;
        }
    }
    return res;
}
};
