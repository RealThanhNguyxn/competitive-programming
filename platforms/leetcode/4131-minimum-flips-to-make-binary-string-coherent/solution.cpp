class Solution {
public:
    int minFlips(string s) {

        // Method 1:
        // TC : O(n)
        // SC : O(1)

        // int n = s.size();
        // int ones = 0, zeros = 0;

        // for(char c : s) {
        //     if(c == '1') ones++;
        //     else zeros++;
        // }

        // // Case 1: make all 0
        // int ans = ones;

        // // Case 2: make all 1
        // ans = min(ans, zeros);

        // // Case 3: keep only one 1
        // ans = min(ans, max(0, ones - 1));

        // // Case 4: keep two 1s at both ends
        // if(n >= 2) 
        // {
        //     int cost = ones;

        //     // first char should be 1
        //     if(s[0] == '1') cost--;

        //     // last char should be 1
        //     if(s[n-1] == '1') cost--;

        //     // flip ends if needed
        //     if(s[0] == '0') cost++;
        //     if(s[n-1] == '0') cost++;

        //     ans = min(ans, cost);
        // }

        // return ans;



        // Method 2:
        // TC : O(n)
        // SC : O(1)

        // f[0] = number of 0s
        // f[1] = number of 1s - 1
        int f[2] = {0, -1};

        for (char &c : s)
            f[c & 1]++;

        // only 0s OR only 1s
        if (!f[0] || f[1] == -1)
            return 0;

        return min(

            // Make all 1s
            f[0],

            // Keep one 1
            // OR keep two boundary 1s
            f[1] - (s.front() & s.back() & 1)
        );
    }
};
