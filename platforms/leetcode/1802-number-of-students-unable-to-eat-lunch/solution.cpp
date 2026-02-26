class Solution {
public:
    int countStudents(vector<int>& students, vector<int>& sandwiches) {
        int cnt[2] = {0, 0};
        
        for (int s : students) {
            ++cnt[s];
        }
        
        for (int s : sandwiches) {
            if (cnt[s] == 0) {
                return cnt[s ^ 1];
            }
            --cnt[s];
        }
        
        return 0;
    }
};
