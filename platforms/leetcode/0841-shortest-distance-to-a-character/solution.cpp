class Solution {
public:
    vector<int> shortestToChar(string s, char c) {
        int length = s.size();
        vector<int> answer(length);
        const int farAway = 1000000000;
        int lastPosition = -farAway;
        for (int i = 0; i < length; i++) {
            if (s[i] == c) {
                lastPosition = i;
            }
            answer[i] = i - lastPosition;
        }
        int nextPosition = farAway;
        for (int i = length - 1; i >= 0; i--) {
            if (s[i] == c) {
                nextPosition = i;
            }
            answer[i] = min(answer[i], nextPosition - i);
        }
        return answer;
    }
};
