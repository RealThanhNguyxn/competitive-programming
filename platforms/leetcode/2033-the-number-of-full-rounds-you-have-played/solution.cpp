class Solution {
public:
    int numberOfRounds(string loginTime, string logoutTime) {
        int start =
            60 * stoi(loginTime.substr(0, 2)) + stoi(loginTime.substr(3));
        int end =
            60 * stoi(logoutTime.substr(0, 2)) + stoi(logoutTime.substr(3));
        if (start > end) {
            end += (60 * 24);
        }
        return max(0, end / 15 - (start + 14) / 15);
        // max(0, floor(end / 15) - ceil(start / 15))
    }
};
