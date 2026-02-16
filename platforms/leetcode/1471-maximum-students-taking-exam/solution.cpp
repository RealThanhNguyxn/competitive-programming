class Solution {
public:
    int n, m;
    vector<int> arr;
    vector<vector<int>> dp;
    int bitCount(int mask){
        int cnt=0;
        while(mask){
            cnt+=(mask&1);
            mask=mask>>1;
        }
        return cnt;
    }
    int f(int r, int currmask){
        if(r==n) return 0;
        if(dp[r][currmask]!=-1) return dp[r][currmask];
        int valid=arr[r];
        int ans=0;
        for(int nextmask=0;nextmask<(1<<m);nextmask++){ // go through all the cases where we can put each seat 2^m
            if((nextmask&valid)==nextmask && !((nextmask>>1)&nextmask)){ //1st cond:if all the seats in the col is not broken, 2nd cond:if good seat not in left or rt
                if(!((currmask>>1)&nextmask) && !((currmask<<1)&nextmask)){ //1st cond:upper left not 1, 2nd cond:upper right not 1
                    int bit=bitCount(nextmask); // count number of bits means correct seats
                    ans=max(ans, bit+f(r+1, nextmask)); // just add those good seats and move to next row taking this curr row
                }
            }
        }
        return dp[r][currmask]=ans;
    }
    int maxStudents(vector<vector<char>>& seats) {
        n=seats.size(), m=seats[0].size(); 

        arr.resize(n);
        dp.resize(n, vector<int>((1<<m), -1));

        for(int i=0;i<n;i++){
            int bit=0;
            for(int j=0;j<m;j++){
                bit = bit*2+(seats[i][j]=='.');
            }
            arr[i]=bit; // arr[i] stores the position of '.' in bits for ['.','#','.'] in bits is [101] for each row
        }

        return f(0, 0);
    }
};
