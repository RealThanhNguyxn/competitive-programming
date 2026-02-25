class Solution {
public:
    int dp[50001][26][3];
    string minCostGoodCaption(string caption) {
        const size_t sz = caption.size();
        if(sz < 3) {
            return "";
        }
        reverse(caption.begin(), caption.end());
        // initialize the first vector
        for(char c ='a'; c <= 'z'; c++) {
            dp[0][c - 'a'][0] = abs(caption[0] - c);
            dp[0][c - 'a'][1] = INT_MAX/2;
            dp[0][c - 'a'][2] = INT_MAX/2;
        }
        int best_run = INT_MAX/2;
        for(size_t i = 1; i < sz; i++) {
            int new_best = INT_MAX/2;
            for(char c ='a'; c <= 'z'; c++) {
                // cost of switching to a new character depends on the minimal cost of completed runs
                dp[i][c - 'a'][0] = abs(caption[i] - c) + best_run;
                // cost to advance from length 1 to length 2
                dp[i][c - 'a'][1] = abs(caption[i] - c) + dp[i-1][c - 'a'][0];
                // cost to advance from length 2 to length 3+ or length 3+ to length 3+
                dp[i][c - 'a'][2] = min(abs(caption[i] - c) + dp[i-1][c - 'a'][1], abs(caption[i] - c) + dp[i - 1][c - 'a'][2]);
                // keep track of cheapest completed run 
                new_best = min(new_best, dp[i][c - 'a'][2]);
            }
            best_run = new_best;
        }
        string output = "";
        int best = INT_MAX;
        int target = -1;
        int index = sz - 1;
        for(int c = 25; c >= 0; c--) {
            if(best >= dp[index][c][2]) {
                target = c;
                best = dp[index][c][2];
            }
        }
        output.append(string(3, 'a'+ target)); 
        // reduce best score
        best -= abs(caption[index--] - 'a' - target);
        best -= abs(caption[index--] - 'a' - target);
        best -= abs(caption[index--] - 'a' - target);
        while(index >= 0) {
            // find the best continuation using a a new character
            int new_target = 26;
            for(int c = 25; c >= 0; c--) {
                if(best == dp[index][c][2]) {
                    new_target = c;
                }
            }
            if(new_target < target || dp[index][target][0] > best && dp[index][target][1] > best && dp[index][target][2] > best) {
                target = new_target;
                output.append(string(3, 'a'+ target)); 
                // reduce best score
                best -= abs(caption[index--] - 'a' - target);
                best -= abs(caption[index--] - 'a' - target);
                best -= abs(caption[index--] - 'a' - target); 
            } else {
                output.push_back('a' + target); 
                best -= abs(caption[index--] - 'a' - target);
            }
        }
        return output;
    }
};
