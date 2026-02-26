class Solution {
public:
    int timeRequiredToBuy(vector<int>& tickets, int k) {
        int answer = 0;
        int tk = tickets[k];
        
        for (int i = 0; i < tickets.size(); ++i) {
            if (i <= k)
                answer += min(tickets[i], tk);
            else
                answer += min(tickets[i], tk - 1);
        }
        
        return answer;
    }
};
