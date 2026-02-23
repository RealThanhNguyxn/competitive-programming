#define mod 1000000007
#define ll long long int

class Solution {
public:
    
    // It means a^n % p
    ll power(ll a, ll n, ll p){
       ll res = 1;
        while(n){
            if(n%2 == 1){
                res = (res * a)%p;
                n--;
            }else{
                a = (a * a)%p;
                n = n/2;
            }
        }
        return res;
    }
    
    int countWays(vector<vector<int>>& ranges) {
        ll ans = 0;
        
        sort(ranges.begin(), ranges.end());
        
        vector<vector<int>> temp;
        temp.push_back({ranges[0]});
        for(int i=1;i<ranges.size();i++){
            int last_fir = temp[temp.size()-1][0];
            int last_val = temp[temp.size()-1][1];
            
            if(ranges[i][0] > last_val){
                temp.push_back(ranges[i]);
            }else{
                temp.pop_back();
                int final_last = max(last_val, ranges[i][1]);
                temp.push_back({last_fir, final_last});
            }
        }
        ans = power(2, temp.size(), mod);
        
        return (int)ans;
        
    }
};
