class Solution {
public:
    long long lcm(long long a, long long b)
    {
        return a/gcd(a,b) * b;
    }
    long long minimumTime(vector<int>& d, vector<int>& r) {

        vector<long long> dnew; dnew.push_back(d[0]); dnew.push_back(d[1]);
        long long lft = 0;
        long long rt = 1e18;
        while(lft<rt)
            {
                long long mid = (lft+rt)/2;

                //mid is our chosen time

                long long hours1 = mid - mid/r[0];
                long long hours2 = mid - mid/r[1];

                long long off = mid/lcm(r[0],r[1]); // how many hours in which both D1 & D2 are recharging
                long long rem = mid - off;

                if(hours1 >= dnew[0] && hours2 >=dnew[1] && rem >= dnew[0]+dnew[1])
                {
                    rt = mid; //we have more than enough time - can try for smaller T
                }else{
                    lft = mid+1; //time is not enough , need to increase T
                }
            }

        return lft;
        
    }
};
